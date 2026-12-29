// Copyright Grigore Victor 315CA

// implementing INFO functions

#include "milestone_1.h"
#include <stdlib.h>
#include <string.h>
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

	print_info_new_obj_details(obj->name, &obj->id, &obj->cid, obj->W, obj->H,
							   &obj->list_count, 1, &obj->rects);

	for (int k = 0; k < obj->list_count; ++k) {
		// now check if is the place or rect
		if (obj->list[k].is_rect == '1') {
			print_info_rect_details((rect_obj_t *)obj->list[k].rp_struct,
									(k + 1)); // index start from 1
		} else {
			print_info_place_details((place_obj_t *)obj->list[k].rp_struct,
									 (k + 1));
		}
		// also the PLACE when i have it (done)
	}

	return '0';
}
