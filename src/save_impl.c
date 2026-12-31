// Copyright Grigore Victor 315CA

// save is easy i have all the information, the only one which i need to
// prelucate is the list with the content, it needs to be in order and unique.
// The rest of the them i already have it

#include "place_impl.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

static int cmp_content_by_cid(const void *a, const void *b);
static int is_unique(generic_list_t *list, int cid);

char run_save(input_data_t *input_data, generic_list_t *news_list,
			  world_t *WORLD)
{
	// first check the file is oppening/creating
	FILE *file = fopen((char *)input_data->param_list[0], "wb");

	if (!file) {
		// error on opening
		print_error_on_file_oppening((char *)input_data->param_list[0]);
		free_input_data(input_data);
		return '2';
	}

	// first get the cid list to have all the data available
	generic_list_t contents_list;
	generic_init_list(&contents_list, sizeof(new_content_t));
	for (int i = 0; i < news_list->count; ++i) {
		new_obj_t *obj = get_item_at_index(news_list, i);
		if (is_unique(&contents_list, obj->content->cid)) {
			generic_add_item(&contents_list, obj->content);
		}
	}

	// sort using qsort like in the deep copy
	qsort(contents_list.list, contents_list.count, contents_list.item_size,
		  cmp_content_by_cid);

	// now write in file
	int32_t next_id = 1;
	if (news_list->count > 0) {
		new_obj_t *last_obj =
			get_item_at_index(news_list, (news_list->count - 1));
		next_id = last_obj->id + 1;
	}
	int32_t world_id = WORLD->obj ? WORLD->obj->id : 0;
	long px = WORLD->obj ? WORLD->Px : 0;
	long py = WORLD->obj ? WORLD->Py : 0;

	fwrite("MTR2", sizeof(char), 4, file);
	fwrite(&news_list->count, sizeof(int32_t), 1,
		   file); // using the specify int to be sure it has the correct size
	fwrite(&contents_list.count, sizeof(int32_t), 1, file);
	fwrite(&next_id, sizeof(int32_t), 1, file);
	fwrite(&world_id, sizeof(int32_t), 1, file);
	fwrite(&px, sizeof(long), 1, file);
	fwrite(&py, sizeof(long), 1, file);

	// calculate the offsets
	int32_t N = news_list->count;
	int32_t M = contents_list.count;
	int32_t off = 36 + N * 8 + M * 8;

	// definitions index (id, offset)
	for (int i = 0; i < N; ++i) {
		new_obj_t *obj = get_item_at_index(news_list, i);
		int32_t id = obj->id;
		fwrite(&id, sizeof(int32_t), 1, file);
		fwrite(&off, sizeof(int32_t), 1, file);
		off += 4 + 4 + (int32_t)strlen(obj->name) + 1;
	}

	// contents index (cid, offset)
	for (int i = 0; i < M; ++i) {
		new_content_t *c = get_item_at_index(&contents_list, i);
		int32_t cid = c->cid;
		fwrite(&cid, sizeof(int32_t), 1, file);
		fwrite(&off, sizeof(int32_t), 1, file);
		off += 8 + 8 + 4;
		for (int j = 0; j < c->list_count; ++j) {
			off += (c->list[j].is_rect == '1') ? 34 : 46;
		}
	}

	for (int i = 0; i < news_list->count; ++i) {
		new_obj_t *obj = get_item_at_index(news_list, i);
		fwrite(&obj->content->cid, sizeof(int32_t), 1, file);
		int32_t name_len = strlen(obj->name) + 1;
		fwrite(&name_len, sizeof(int32_t), 1, file);
		fwrite(obj->name, sizeof(char), name_len, file);
	}

	for (int i = 0; i < contents_list.count; ++i) {
		new_content_t *c = get_item_at_index(&contents_list, i);
		// w,h long
		fwrite(c->W, sizeof(long), 1, file);
		fwrite(c->H, sizeof(long), 1, file);
		fwrite(&c->list_count, sizeof(int32_t), 1, file);
		for (int j = 0; j < c->list_count; ++j) {
			rect_place_list_t *rpf = &c->list[j];
			if (rpf->is_rect == '1') {
				rect_obj_t *rect = rpf->rp_struct;
				uint8_t type = 1;
				fwrite(&type, sizeof(uint8_t), 1, file);
				fwrite(rect->x, sizeof(long), 1, file);
				fwrite(rect->y, sizeof(long), 1, file);
				fwrite(rect->w, sizeof(long), 1, file);
				fwrite(rect->h, sizeof(long), 1, file);
				uint8_t col = (uint8_t)*rect->col;
				fwrite(&col, sizeof(uint8_t), 1, file);
			} else {
				place_obj_t *place = rpf->rp_struct;
				uint8_t type = 2;
				fwrite(&type, sizeof(uint8_t), 1, file);
				fwrite(&place->new_obj->id, sizeof(int32_t), 1, file);
				fwrite(place->x, sizeof(long), 1, file);
				fwrite(place->y, sizeof(long), 1, file);
				uint8_t o = (uint8_t)*place->o;
				fwrite(&o, sizeof(uint8_t), 1, file);
				int32_t cols = (int32_t)*place->cols;
				int32_t rows = (int32_t)*place->rows;
				fwrite(&cols, sizeof(int32_t), 1, file);
				fwrite(&rows, sizeof(int32_t), 1, file);
				fwrite(place->px, sizeof(long), 1, file);
				fwrite(place->py, sizeof(long), 1, file);
			}
		}
	}

	fclose(file);
	generic_free_list(&contents_list);
	print_save_success(N, M, input_data->param_list[0]);
	free(input_data->param_list[0]);
	return '0';
}

static int cmp_content_by_cid(const void *a, const void *b)
{
	const new_content_t *ca = (const new_content_t *)a;
	const new_content_t *cb = (const new_content_t *)b;
	return ca->cid - cb->cid;
}

static int is_unique(generic_list_t *list, int cid)
{
	for (int i = 0; i < list->count; ++i) {
		new_content_t *c = get_item_at_index(list, i);
		if (c->cid == cid) {
			return 0;
		}
	}
	return 1;
}