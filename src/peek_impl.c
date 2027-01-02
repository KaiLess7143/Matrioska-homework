// Copyright Grigore Victor 315Ca

#include "place_impl.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long get_file_size(FILE *file);
static int find_offset_in_index(FILE *file, long index_start, int count,
								int target_id, int *out_offset);
static char *read_def_name_at(FILE *file, int offset, long min_size,
							  long file_size, int *out_cid);

static char peek_fail(FILE *file, char *name, char **lines, int n,
					  input_data_t *input_data, char is_invalid);

char run_peek(input_data_t *input_data)
{
	// 1. try opening the file
	char *filename = (char *)input_data->param_list[0];
	FILE *file = fopen(filename, "rb");
	if (!file) {
		print_error_on_file_oppening(filename);
		free_input_data(input_data);
		return '2';
	}

	// 2. read header (first 36 bytes)
	char file_type[4];
	int32_t N = 0, M = 0, next_id = 1, world_id = 0;
	long px = 0, py = 0;

	if (read_antent(file_type, &N, &M, &next_id, &world_id, &px, &py, file) ==
		'2') {
		free_input_data(input_data);
		return '2';
	}

	long file_size = get_file_size(file);
	long min_size = 36L + ((long)N + (long)M) * 8L;
	if (N < 0 || M < 0 || file_size < min_size) {
		return peek_fail(file, NULL, NULL, 0, input_data, 1);
	}

	// 3. find target id in definitions index
	long id = *(long *)input_data->param_list[1];
	int id_offset = 0;
	int found = find_offset_in_index(file, 36L, N, id, &id_offset);
	if (found == -1) {
		return peek_fail(file, NULL, NULL, 0, input_data, 1);
	}
	if (found == 0) {
		print_id_not_found(id);
		return peek_fail(file, NULL, NULL, 0, input_data, 0);
	}

	// 4. jump to definition and read cid + name
	int cid = 0;
	char *name = read_def_name_at(file, id_offset, min_size, file_size, &cid);
	if (!name) {
		return peek_fail(file, NULL, NULL, 0, input_data, 1);
	}

	// 5. find cid in contents index
	int cid_offset = 0;
	int cid_found =
		find_offset_in_index(file, 36L + (long)N * 8L, M, cid, &cid_offset);
	if (cid_found <= 0) {
		return peek_fail(file, name, NULL, 0, input_data, 1);
	}

	// 6. jump to content and read W, H, n
	if (cid_offset < min_size || (long)cid_offset + 20L > file_size) {
		return peek_fail(file, name, NULL, 0, input_data, 1);
	}
	fseek(file, cid_offset, SEEK_SET);

	long long W = 0, H = 0;
	int32_t n = 0;
	if (fread(&W, sizeof(long long), 1, file) != 1 ||
		fread(&H, sizeof(long long), 1, file) != 1 ||
		fread(&n, sizeof(int32_t), 1, file) != 1 || n < 0) {
		return peek_fail(file, name, NULL, 0, input_data, 1);
	}

	// 7. read elements and format each line with snprintf
	char **lines = NULL;
	if (n > 0) {
		lines = calloc((size_t)n, sizeof(char *));
		if (!lines) {
			return peek_fail(file, name, NULL, 0, input_data, 1);
		}
	}

	for (int i = 0; i < n; ++i) {
		uint8_t type = 0;
		if (fread(&type, sizeof(uint8_t), 1, file) != 1) {
			return peek_fail(file, name, lines, n, input_data, 1);
		}

		if (type == 1) {
			// RECT: x, y, w, h (long long), col (unsigned char) = 33 bytes
			long long x = 0, y = 0, w = 0, h = 0;
			uint8_t col = 0;
			if (fread(&x, sizeof(long long), 1, file) != 1 ||
				fread(&y, sizeof(long long), 1, file) != 1 ||
				fread(&w, sizeof(long long), 1, file) != 1 ||
				fread(&h, sizeof(long long), 1, file) != 1 ||
				fread(&col, sizeof(uint8_t), 1, file) != 1) {
				return peek_fail(file, name, lines, n, input_data, 1);
			}

			int len = snprintf(NULL, 0, "%d RECT %lld %lld %lld %lld %u", i + 1,
							   x, y, w, h, (unsigned int)col);
			lines[i] = malloc((size_t)len + 1);
			if (!lines[i]) {
				return peek_fail(file, name, lines, n, input_data, 1);
			}
			snprintf(lines[i], (size_t)len + 1,
					 "%d RECT %lld %lld %lld %lld %u", i + 1, x, y, w, h,
					 (unsigned int)col);
		} else if (type == 2) {
			// PLACE: comp_id (int), x, y (long long), o (uint8_t),
			//        cols, rows (int), px, py (long long) = 45 bytes
			int32_t comp_id = 0, cols = 0, rows = 0;
			long long x = 0, y = 0, ppx = 0, ppy = 0;
			uint8_t o = 0;
			if (fread(&comp_id, sizeof(int32_t), 1, file) != 1 ||
				fread(&x, sizeof(long long), 1, file) != 1 ||
				fread(&y, sizeof(long long), 1, file) != 1 ||
				fread(&o, sizeof(uint8_t), 1, file) != 1 ||
				fread(&cols, sizeof(int32_t), 1, file) != 1 ||
				fread(&rows, sizeof(int32_t), 1, file) != 1 ||
				fread(&ppx, sizeof(long long), 1, file) != 1 ||
				fread(&ppy, sizeof(long long), 1, file) != 1) {
				return peek_fail(file, name, lines, n, input_data, 1);
			}

			// save position in content, jump to get child name, return
			long saved_pos = ftell(file);
			int comp_off = 0;
			if (find_offset_in_index(file, 36L, N, comp_id, &comp_off) <= 0) {
				return peek_fail(file, name, lines, n, input_data, 1);
			}
			char *comp_name =
				read_def_name_at(file, comp_off, min_size, file_size, NULL);
			if (!comp_name) {
				return peek_fail(file, name, lines, n, input_data, 1);
			}
			fseek(file, saved_pos, SEEK_SET);

			int len = snprintf(
				NULL, 0, "%d PLACE %s %lld %lld %u %d %d %lld %lld", i + 1,
				comp_name, x, y, (unsigned int)o, cols, rows, ppx, ppy);
			lines[i] = malloc((size_t)len + 1);
			if (!lines[i]) {
				free(comp_name);
				return peek_fail(file, name, lines, n, input_data, 1);
			}
			snprintf(lines[i], (size_t)len + 1,
					 "%d PLACE %s %lld %lld %u %d %d %lld %lld", i + 1,
					 comp_name, x, y, (unsigned int)o, cols, rows, ppx, ppy);
			free(comp_name);
		} else {
			return peek_fail(file, name, lines, n, input_data, 1);
		}
	}

	print_peek_sucess(name, id, cid, W, H, n, lines);

	// cleanup
	for (int i = 0; i < n; ++i) {
		free(lines[i]);
	}
	free(lines);
	free(name);
	fclose(file);
	free_input_data(input_data);
	return '0';
}

static long get_file_size(FILE *file)
{
	long curr = ftell(file);
	fseek(file, 0, SEEK_END);
	long size = ftell(file);
	fseek(file, curr, SEEK_SET);
	return size;
}

static int find_offset_in_index(FILE *file, long index_start, int count,
								int target_id, int *out_offset)
{
	fseek(file, index_start, SEEK_SET);
	for (int i = 0; i < count; ++i) {
		int32_t cur_id = 0, cur_off = 0;
		if (fread(&cur_id, sizeof(int32_t), 1, file) != 1 ||
			fread(&cur_off, sizeof(int32_t), 1, file) != 1) {
			return -1;
		}
		if (cur_id == target_id) {
			*out_offset = cur_off;
			return 1;
		}
	}
	return 0;
}

static char *read_def_name_at(FILE *file, int offset, long min_size,
							  long file_size, int *out_cid)
{
	if (offset < min_size || (long)offset + 8L > file_size) {
		return NULL;
	}
	fseek(file, offset, SEEK_SET);

	int32_t cid = 0, name_len = 0;
	if (fread(&cid, sizeof(int32_t), 1, file) != 1 ||
		fread(&name_len, sizeof(int32_t), 1, file) != 1 || name_len <= 0 ||
		(long)offset + 8L + (long)name_len > file_size) {
		return NULL;
	}

	char *name = malloc((size_t)name_len);
	if (!name ||
		fread(name, sizeof(char), (size_t)name_len, file) != (size_t)name_len ||
		name[name_len - 1] != '\0') {
		free(name);
		return NULL;
	}
	if (out_cid) {
		*out_cid = cid;
	}
	return name;
}

static char peek_fail(FILE *file, char *name, char **lines, int n,
					  input_data_t *input_data, char is_invalid)
{
	if (lines) {
		for (int i = 0; i < n; ++i) {
			free(lines[i]);
		}
		free(lines);
	}
	free(name);
	if (file) {
		fclose(file);
	}
	if (is_invalid) {
		print_invalid_file();
	}
	free_input_data(input_data);
	return '2';
}
