// Copyright Grigore Victor 315CA

// implementing INFO functions

#include "milestone_1.h"
#include <stdlib.h>
#include <string.h>
#define LIMIT 1000000000000000000LL
static long count_rects(new_content_t *content);

// need to reach the CAP 5 nu finish the function
char run_info(input_data_t *input_data, generic_list_t *news_list)
{
	// check the name match in news list (same as in RECT)
	char *name = input_data->param_list[0];
	int id = -1; // unitialized
	new_obj_t *obj = NULL;
	for (int i = 0; i < news_list->count; ++i) {
		obj = (new_obj_t *)get_item_at_index(news_list, i);
		if (strcmp(name, obj->name) == 0) {
			id = i; // find the match and break
			break;
		}
	}

	if (id == -1) {
		print_name_not_found(name);
		return '2';
	}

	// at this point we need to print the neww_obj details and rect if it exist,
	// at cap. 5 need to add for PLACE

	// free the name from input data cuz we have it in the obj
	free(input_data->param_list[0]);

	print_info_new_obj_details(obj->name, &obj->id, &obj->content->cid,
							   obj->content->W, obj->content->H,
							   &obj->content->list_count, obj->content->shared,
							   count_rects(obj->content));

	for (int k = 0; k < obj->content->list_count; ++k) {
		// now check if is the place or rect
		if (obj->content->list[k].is_rect == '1') {
			print_info_rect_details(
				(rect_obj_t *)obj->content->list[k].rp_struct,
				(k + 1)); // index start from 1
		} else {
			print_info_place_details(
				(place_obj_t *)obj->content->list[k].rp_struct, (k + 1));
		}
		// also the PLACE when i have it (done)
	}

	return '0';
}

static long count_rects(new_content_t *content)
{
	if (!content) {
		return 0;
	}

	long total = 0;
	for (int i = 0; i < content->list_count; ++i) {
		if (content->list[i].is_rect == '1') {
			if (total < LIMIT) {
				total++;
			}
		} else {
			place_obj_t *place = (place_obj_t *)content->list[i].rp_struct;
			long child_rects = count_rects(place->new_obj->content);
			long place_rects = 0;

			if (child_rects > 0) {
				if (*place->cols <= LIMIT / *place->rows / child_rects) {
					place_rects = (*place->cols) * (*place->rows) * child_rects;
				} else {
					place_rects = LIMIT;
				}
			}

			if (LIMIT - total <= place_rects) {
				return LIMIT;
			}
			total += place_rects;
		}
	}
	return total;
}
