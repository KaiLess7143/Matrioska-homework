// Copyright Grigore Victor 315CA

// we need to free the current memory than read from the file and save in some
// tmp list if the read is succsesful than addign the news elements than the
// content to the news

#include "place_impl.h"
#include "routing.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char load_fail(FILE *file, generic_list_t *tmp_news,
					  generic_list_t *tmp_contents, generic_list_t *tmp_cids,
					  input_data_t *input_data, rect_obj_t *pending_rect,
					  place_obj_t *pending_place);

char read_antent(char *file_type, int32_t *N, int32_t *M, int32_t *next_id,
				 int32_t *world_id, long *px, long *py, FILE *file);

char run_load(input_data_t *input_data, generic_list_t *news_list,
			  world_t *WORLD, dependencies_t *DEP)
{
	char *filename = (char *)input_data->param_list[0];
	FILE *file = fopen(filename, "rb");
	if (!file) {
		print_error_on_file_oppening(filename);
		free_input_data(input_data);
		return '2';
	}

	// 1. read header (36 bytes)
	char file_type[4];
	int32_t N = 0, M = 0, next_id = 1, world_id = 0;
	long px = 0, py = 0;

	if (read_antent(file_type, &N, &M, &next_id, &world_id, &px, &py, file) ==
		'2') {
		free_input_data(input_data);
		return '2';
	}

	// 2. create the temporary generic lists
	generic_list_t tmp_news;
	generic_list_t tmp_contents;
	generic_list_t tmp_cids;
	generic_init_list(&tmp_news, sizeof(new_obj_t *));
	generic_init_list(&tmp_contents, sizeof(new_content_t *));
	generic_init_list(&tmp_cids, sizeof(int32_t));

	// read definitions index directly into tmp_news
	for (int i = 0; i < N; ++i) {
		int32_t id = 0, offset = 0;
		if (fread(&id, sizeof(int32_t), 1, file) != 1 ||
			fread(&offset, sizeof(int32_t), 1, file) != 1) {
			print_invalid_file();
			return load_fail(file, &tmp_news, &tmp_contents, &tmp_cids,
							 input_data, NULL, NULL);
		}
		new_obj_t *obj = calloc(1, sizeof(new_obj_t));
		obj->id = id;
		generic_add_item(&tmp_news, &obj);
	}

	// read contents index directly into tmp_contents
	for (int i = 0; i < M; ++i) {
		int32_t cid = 0, offset = 0;
		if (fread(&cid, sizeof(int32_t), 1, file) != 1 ||
			fread(&offset, sizeof(int32_t), 1, file) != 1) {
			print_invalid_file();
			return load_fail(file, &tmp_news, &tmp_contents, &tmp_cids,
							 input_data, NULL, NULL);
		}
		new_content_t *c = calloc(1, sizeof(new_content_t));
		c->cid = cid;
		generic_add_item(&tmp_contents, &c);
	}

	// 3. read N definitions into the existing pointers in tmp_news
	for (int i = 0; i < N; ++i) {
		new_obj_t *obj = *(new_obj_t **)get_item_at_index(&tmp_news, i);
		int32_t cid = 0, name_len = 0;
		if (fread(&cid, sizeof(int32_t), 1, file) != 1 ||
			fread(&name_len, sizeof(int32_t), 1, file) != 1 || name_len <= 0) {
			print_invalid_file();
			return load_fail(file, &tmp_news, &tmp_contents, &tmp_cids,
							 input_data, NULL, NULL);
		}

		obj->name = malloc(name_len);
		if (!obj->name ||
			fread(obj->name, sizeof(char), name_len, file) !=
				(size_t)name_len ||
			obj->name[name_len - 1] != '\0') {
			print_invalid_file();
			return load_fail(file, &tmp_news, &tmp_contents, &tmp_cids,
							 input_data, NULL, NULL);
		}
		generic_add_item(&tmp_cids, &cid);
	}

	// 4. read M contents into the existing pointers in tmp_contents
	for (int i = 0; i < M; ++i) {
		new_content_t *c =
			*(new_content_t **)get_item_at_index(&tmp_contents, i);
		c->W = malloc(sizeof(long));
		c->H = malloc(sizeof(long));

		if (fread(c->W, sizeof(long), 1, file) != 1 ||
			fread(c->H, sizeof(long), 1, file) != 1 ||
			fread(&c->list_count, sizeof(int32_t), 1, file) != 1 ||
			c->list_count < 0) {
			print_invalid_file();
			return load_fail(file, &tmp_news, &tmp_contents, &tmp_cids,
							 input_data, NULL, NULL);
		}

		c->list = c->list_count > 0
					  ? calloc(c->list_count, sizeof(rect_place_list_t))
					  : NULL;

		for (int j = 0; j < c->list_count; ++j) {
			uint8_t type = 0;
			if (fread(&type, sizeof(uint8_t), 1, file) != 1) {
				print_invalid_file();
				return load_fail(file, &tmp_news, &tmp_contents, &tmp_cids,
								 input_data, NULL, NULL);
			}

			if (type == 1) {
				rect_obj_t *rect = calloc(1, sizeof(rect_obj_t));
				rect->x = malloc(sizeof(long));
				rect->y = malloc(sizeof(long));
				rect->w = malloc(sizeof(long));
				rect->h = malloc(sizeof(long));
				rect->col = malloc(sizeof(long));
				long col = 0;

				if (fread(rect->x, sizeof(long), 1, file) != 1 ||
					fread(rect->y, sizeof(long), 1, file) != 1 ||
					fread(rect->w, sizeof(long), 1, file) != 1 ||
					fread(rect->h, sizeof(long), 1, file) != 1 ||
					fread(&col, sizeof(char), 1, file) != 1) {
					print_invalid_file();
					return load_fail(file, &tmp_news, &tmp_contents, &tmp_cids,
									 input_data, rect, NULL);
				}
				*rect->col = (long)col;
				c->list[j].is_rect = '1';
				c->list[j].rp_struct = rect;
			} else if (type == 2) {
				place_obj_t *place = calloc(1, sizeof(place_obj_t));
				int32_t comp_id = 0, cols = 0, rows = 0;
				uint8_t o = 0;
				place->x = malloc(sizeof(long));
				place->y = malloc(sizeof(long));
				place->o = malloc(sizeof(long));
				place->cols = malloc(sizeof(long));
				place->rows = malloc(sizeof(long));
				place->px = malloc(sizeof(long));
				place->py = malloc(sizeof(long));
				if (fread(&comp_id, sizeof(int32_t), 1, file) != 1 ||
					fread(place->x, sizeof(long), 1, file) != 1 ||
					fread(place->y, sizeof(long), 1, file) != 1 ||
					fread(&o, sizeof(uint8_t), 1, file) != 1 ||
					fread(&cols, sizeof(int32_t), 1, file) != 1 ||
					fread(&rows, sizeof(int32_t), 1, file) != 1 ||
					fread(place->px, sizeof(long), 1, file) != 1 ||
					fread(place->py, sizeof(long), 1, file) != 1) {
					print_invalid_file();
					return load_fail(file, &tmp_news, &tmp_contents, &tmp_cids,
									 input_data, NULL, place);
				}
				*place->o = (char)o;
				*place->cols = cols;
				*place->rows = rows;

				// link place->new_obj using comp_id from tmp_news
				new_obj_t *ref = NULL;
				for (int k = 0; k < N; ++k) {
					new_obj_t *cand =
						*(new_obj_t **)get_item_at_index(&tmp_news, k);
					if (cand->id == comp_id) {
						ref = cand;
						break;
					}
				}
				if (!ref) {
					print_invalid_file();
					return load_fail(file, &tmp_news, &tmp_contents, &tmp_cids,
									 input_data, NULL, place);
				}
				place->new_obj = ref;

				c->list[j].is_rect = '0';
				c->list[j].rp_struct = place;
			} else {
				print_invalid_file();
				return load_fail(file, &tmp_news, &tmp_contents, &tmp_cids,
								 input_data, NULL, NULL);
			}
		}
	}

	fclose(file);

	// 5. Read succeeded completely! Link contents to news
	for (int i = 0; i < N; ++i) {
		new_obj_t *obj = *(new_obj_t **)get_item_at_index(&tmp_news, i);
		int32_t cid = *(int32_t *)get_item_at_index(&tmp_cids, i);
		new_content_t *matched = NULL;
		for (int j = 0; j < M; ++j) {
			new_content_t *c =
				*(new_content_t **)get_item_at_index(&tmp_contents, j);
			if (c->cid == cid) {
				matched = c;
				break;
			}
		}
		if (!matched) {
			print_invalid_file();
			return load_fail(NULL, &tmp_news, &tmp_contents, &tmp_cids,
							 input_data, NULL, NULL);
		}
		obj->content = matched;
		matched->shared++;
	}

	// Calculate end_x, end_y and rebuild fingerprints for all PLACE entries
	for (int i = 0; i < M; ++i) {
		new_content_t *c =
			*(new_content_t **)get_item_at_index(&tmp_contents, i);
		for (int j = 0; j < c->list_count; ++j) {
			if (c->list[j].is_rect == '0') {
				place_obj_t *place = c->list[j].rp_struct;
				new_obj_t *child_obj = place->new_obj;

				long child_W = *child_obj->content->W;
				long child_H = *child_obj->content->H;
				long o_val = (long)*place->o;
				if (o_val == 1 || o_val == 3 || o_val == 5 || o_val == 7) {
					long tmp = child_W;
					child_W = child_H;
					child_H = tmp;
				}

				place->end_x = malloc(sizeof(long));
				place->end_y = malloc(sizeof(long));
				*place->end_x =
					*place->x + (*place->cols - 1) * *place->px + child_W;
				*place->end_y =
					*place->y + (*place->rows - 1) * *place->py + child_H;
				place->component_name = child_obj->name;
				place->id = j + 1;

				// add fingerprint directly into c->place_fingerprints_list
				if (c->plf_count >= c->plf_capacity) {
					place_fingerprints_t *temp = malloc(
						(c->plf_capacity + 4) * sizeof(place_fingerprints_t));
					if (c->place_fingerprints_list) {
						memcpy(temp, c->place_fingerprints_list,
							   c->plf_count * sizeof(place_fingerprints_t));
					}
					free(c->place_fingerprints_list);
					c->place_fingerprints_list = temp;
					c->plf_capacity += 4;
				}

				c->place_fingerprints_list[c->plf_count].start_x = place->x;
				c->place_fingerprints_list[c->plf_count].start_y = place->y;
				c->place_fingerprints_list[c->plf_count].end_x = place->end_x;
				c->place_fingerprints_list[c->plf_count].end_y = place->end_y;
				c->place_fingerprints_list[c->plf_count].place_id = place->id;
				c->plf_count++;
			}
		}
	}

	// Replace current state
	FREE_ALL(DEP->lists);
	generic_init_list(news_list, sizeof(new_obj_t *));
	name_list_t *name_list = init_name_list(); // change also the name list
	for (int i = 0; i < N; ++i) {
		new_obj_t *obj = *(new_obj_t **)get_item_at_index(&tmp_news, i);
		generic_add_item(news_list, &obj);
		add_name_to_list(name_list, obj->name);
	}

	// Restore WORLD
	WORLD->obj = NULL;
	WORLD->name = NULL;
	WORLD->Px = 0;
	WORLD->Py = 0;
	if (world_id != 0) {
		for (int i = 0; i < news_list->count; ++i) {
			new_obj_t *obj = *(new_obj_t **)get_item_at_index(news_list, i);
			if (obj->id == world_id) {
				WORLD->obj = obj;
				WORLD->Px = px;
				WORLD->name = obj->name;
				WORLD->Py = py;
				break;
			}
		}
	}
	get_new_id(next_id == 1 ? -1 : (next_id - 1));
	// we init the new with the last id
	print_load_success(N, M, filename);
	generic_free_list(&tmp_news);
	generic_free_list(&tmp_contents);
	generic_free_list(&tmp_cids);
	free_input_data(input_data);
	return '0';
}

static char load_fail(FILE *file, generic_list_t *tmp_news,
					  generic_list_t *tmp_contents, generic_list_t *tmp_cids,
					  input_data_t *input_data, rect_obj_t *pending_rect,
					  place_obj_t *pending_place)
{
	if (pending_rect) {
		free(pending_rect->x);
		free(pending_rect->y);
		free(pending_rect->w);
		free(pending_rect->h);
		free(pending_rect->col);
		free(pending_rect);
	}
	if (pending_place) {
		free(pending_place->x);
		free(pending_place->y);
		free(pending_place->o);
		free(pending_place->cols);
		free(pending_place->rows);
		free(pending_place->px);
		free(pending_place->py);
		free(pending_place);
	}

	for (int i = 0; i < tmp_news->count; ++i) {
		new_obj_t *obj = *(new_obj_t **)get_item_at_index(tmp_news, i);
		free(obj->name);
		free(obj);
	}
	for (int i = 0; i < tmp_contents->count; ++i) {
		new_content_t *c =
			*(new_content_t **)get_item_at_index(tmp_contents, i);
		for (int j = 0; j < c->list_count; ++j) {
			if (!c->list || !c->list[j].rp_struct) {
				break;
			}
			if (c->list[j].is_rect == '1') {
				rect_obj_t *r = c->list[j].rp_struct;
				free(r->x);
				free(r->y);
				free(r->w);
				free(r->h);
				free(r->col);
				free(r);
			} else {
				place_obj_t *p = c->list[j].rp_struct;
				free(p->x);
				free(p->y);
				free(p->o);
				free(p->cols);
				free(p->rows);
				free(p->px);
				free(p->py);
				free(p);
			}
		}
		free(c->list);
		free(c->W);
		free(c->H);
		free(c);
	}

	generic_free_list(tmp_news);
	generic_free_list(tmp_contents);
	generic_free_list(tmp_cids);
	if (file) {
		fclose(file);
	}
	free_input_data(input_data);
	return '2';
}

char read_antent(char *file_type, int32_t *N, int32_t *M, int32_t *next_id,
				 int32_t *world_id, long *px, long *py, FILE *file)
{

	if (fread(file_type, sizeof(char), 4, file) != 4 ||
		memcmp(file_type, "MTR2", 4) != 0 ||
		fread(N, sizeof(int32_t), 1, file) != 1 ||
		fread(M, sizeof(int32_t), 1, file) != 1 ||
		fread(next_id, sizeof(int32_t), 1, file) != 1 ||
		fread(world_id, sizeof(int32_t), 1, file) != 1 ||
		fread(px, sizeof(long), 1, file) != 1 ||
		fread(py, sizeof(long), 1, file) != 1) {
		print_invalid_file();
		fclose(file);
		return '2';
	}

	return '0';
}
