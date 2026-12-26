// Copyright Grigore Victor 315CA

#include "process_check_input.h"
#include "milestone_1.h"
#include "print_func.h"
#include <stdlib.h>

char run_probe(input_data_t *input_data, world_t *WORLD)
{

	if (!WORLD->name || !WORLD->obj) {
		// No world
		print_no_world();
		free_input_data(input_data);
		return '2'; // 2 cuz its consider to be an error
	}

	// check if the coord are in frame
	new_obj_t *obj = WORLD->obj;
	if (!(*(long *)input_data->param_list[0] >= 0 &&
		  *(long *)input_data->param_list[0] <= *obj->W &&
		  *(long *)input_data->param_list[1] >= 0 &&
		  *(long *)input_data->param_list[1] <= *obj->H)) {
		print_probe_success(0, 0, 0, NULL,
							NULL); // just print 0 with cthe color
		free_input_data(input_data);
		return '0';
	}
	// now find or not the cell
	rect_obj_t *rect_list = obj->list;
	for (int i = (obj->rect_count - 1); i >= 0; --i) {
		// we need to check if our cord are inside the rect
		// check the first aka w
		if (!(*(long *)input_data->param_list[0] >= *rect_list[i].x &&
			  *(long *)input_data->param_list[0] <
				  (*rect_list[i].w +
				   *rect_list[i].x))) { // at the second < cuz it index by 0
			// not the one
			continue;
		}
		// check the y aka h
		if (!(*(long *)input_data->param_list[1] >= *rect_list[i].y &&
			  *(long *)input_data->param_list[1] <
				  (*rect_list[i].h + *rect_list[i].y))) {
			// not the one
			continue;
		}
		// if we got here the coord are inside the are so print the color and
		// finish
		print_probe_success(*rect_list[i].col, 0, 0, obj->name,
							&rect_list[i].id);
		free_input_data(input_data);
		return '0';
	}

	// if we are here we not found the cell so 0
	print_probe_success(0, 0, 0, NULL,
						NULL); // just print 0 with cthe color
	free_input_data(input_data);
	return '0';
}