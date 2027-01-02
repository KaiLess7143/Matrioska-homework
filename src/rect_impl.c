// Copyright Grigore Victor 315CA

#include "milestone_1.h"
#include <string.h>

int get_rect_place_id(void)
{
	static int rect_place_id = 0;
	rect_place_id++;
	return rect_place_id;
}

static char add_rect_to_new_obj(void **param_list, new_obj_t *obj)
{
	if (obj->content->list_count < obj->content->list_capacity) {
		int idx = obj->content->list_count;
		// aloc the struct for the rect
		rect_obj_t *rect_obj = malloc(sizeof(rect_obj_t));

		if (!rect_obj) {
			return '1';
		}

		rect_obj->x = (long *)param_list[1];
		rect_obj->y = (long *)param_list[2];
		rect_obj->w = (long *)param_list[3];
		rect_obj->h = (long *)param_list[4];
		rect_obj->col = (long *)param_list[5];
		rect_obj->id = get_rect_place_id();

		obj->content->list_count++;

		obj->content->list[idx].rp_struct = rect_obj;
		obj->content->list[idx].is_rect = '1';
	} else {
		// same for malloc from new_name
		rect_place_list_t *temp = malloc((obj->content->list_capacity + 4) *
										 sizeof(rect_place_list_t));
		if (!temp) {
			return '1';
		}

		obj->content->list_capacity += 4;
		// temp has worked so we increase the capacity

		if (obj->content->list) { // the list need to have sth init
			memcpy(temp, obj->content->list,
				   sizeof(rect_place_list_t) * obj->content->list_count);
		}
		int idx = obj->content->list_count;
		// aloc the struct for the rect
		rect_obj_t *rect_obj = malloc(sizeof(rect_obj_t));

		if (!rect_obj) {
			free(temp);
			return '1';
		}

		rect_obj->x = (long *)param_list[1];
		rect_obj->y = (long *)param_list[2];
		rect_obj->w = (long *)param_list[3];
		rect_obj->h = (long *)param_list[4];
		rect_obj->col = (long *)param_list[5];
		rect_obj->id = get_rect_place_id();

		temp[idx].rp_struct = rect_obj;
		temp[idx].is_rect = '1';

		free(obj->content->list);
		obj->content->list = temp;

		obj->content->list_count++;
	}
	return '0';
}

char run_rect(input_data_t *input_data, generic_list_t *news_list)
{
	// check if the rect name match one of the news list names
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

	// invalid argument (w < 1 , h < 1 , col not include in {1 .. 255})
	if (*(long *)input_data->param_list[3] < 1 ||
		*(long *)input_data->param_list[4] < 1 ||
		*(long *)input_data->param_list[5] < 1 ||
		*(long *)input_data->param_list[5] > 255) {
		free_input_data(input_data);
		print_invalid_argument();
		return '2';
	}

	// out of frame
	if ((*(long *)input_data->param_list[1] +
		 *(long *)input_data->param_list[3]) > *obj->content->W ||
		(*(long *)input_data->param_list[2] +
		 *(long *)input_data->param_list[4]) > *obj->content->H ||
		*(long *)input_data->param_list[1] < 0 ||
		*(long *)input_data->param_list[2] < 0) {
		print_out_of_frame();
		free_input_data(input_data);
		return '2';
	}

	// in case of some error abort and free memory
	if (add_rect_to_new_obj(input_data->param_list, obj) == '1') {
		free_input_data(input_data);
		return '1';
	}

	print_rect_success(input_data->param_list[0], obj->content->list_count);

	free(input_data->param_list[0]); // free the name of the new_obj, we do not
									 // need to store it
	return '0';
}
