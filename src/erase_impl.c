// Copyright Grigore Victor 315CA

#include "place_impl.h"
#include <string.h>

char run_erase(input_data_t *input_data, generic_list_t *news_list)
{

	// check the name if it exist than the K is in range
	// same code as in rect
	char *name = input_data->param_list[0];
	int id = -1; // unitialized
	new_obj_t *obj = NULL;
	for (int i = 0; i < news_list->count; ++i) {
		obj = *(new_obj_t **)get_item_at_index(news_list, i);
		if (strcmp(name, obj->name) == 0) {
			id = i; // find the match and break
			break;
		}
	}
	// name not found
	if (id == -1) {
		print_name_not_found(name);
		free_input_data(input_data);
		return '2'; // just continue
	}

	if (*(long *)input_data->param_list[1] < 1 ||
		*(long *)input_data->param_list[1] > obj->content->list_count) {
		print_no_such_element();
		free_input_data(input_data);
		return '2';
	}
	long idx = *(long *)input_data->param_list[1] - 1;

	rect_place_list_t *what = &obj->content->list[idx];

	if (what->is_rect == '1') {
		rect_obj_t *r = (rect_obj_t *)what->rp_struct;
		free(r->x);
		free(r->y);
		free(r->w);
		free(r->h);
		free(r->col);
		free(r);
	} else {
		place_obj_t *p = (place_obj_t *)what->rp_struct;

		// sremove the fingeprint
		for (int i = 0; i < obj->content->plf_count; ++i) {
			if (obj->content->place_fingerprints_list[i].place_id == p->id) {
				for (int j = i; j < obj->content->plf_count - 1; ++j) {
					obj->content->place_fingerprints_list[j] =
						obj->content->place_fingerprints_list[j + 1];
				}
				obj->content->plf_count--;
				break;
			}
		}

		free(p->x);
		free(p->y);
		free(p->o);
		free(p->cols);
		free(p->rows);
		free(p->px);
		free(p->py);
		free(p->end_x);
		free(p->end_y);
		free(p);
		// free just on the place pointer not on the new_obj or component_name
	}

	// override the element
	for (int i = idx; i < obj->content->list_count - 1; ++i) {
		obj->content->list[i] = obj->content->list[i + 1];
	}
	obj->content->list_count--;

	print_erase_success(name, idx + 1);
	free_input_data(input_data);
	return '0';
}
