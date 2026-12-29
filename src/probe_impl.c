// Copyright Grigore Victor 315CA

#include "milestone_1.h"
#include <stdio.h>
#include <stdlib.h>

static int get_color(long *u, long *v, new_obj_t *obj,
					 generic_list_t *output_list);

static probe_cell_color_t color_formula(long *u, long *v, place_obj_t *place);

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
		  *(long *)input_data->param_list[0] < *obj->W &&
		  *(long *)input_data->param_list[1] >= 0 &&
		  *(long *)input_data->param_list[1] < *obj->H)) {
		print_probe_success(0, 0, 0, NULL); // just print 0 with cthe color
		free_input_data(input_data);
		return '0';
	}
	// now find or not the cell
	generic_list_t output_list;
	generic_init_list(&output_list, sizeof(char *));
	int color = get_color((long *)input_data->param_list[0],
						  (long *)input_data->param_list[1], obj, &output_list);

	if (color == -1) {
		free_input_data(input_data);
		generic_free_list(&output_list);
		return '1';
	}

	if (color) {
		print_probe_success(color, 0, 0, &output_list);
	} else {
		// if we are here we not found the cell so 0
		print_probe_success(0, 0, 0, NULL); // just print 0 with cthe color
	}
	free_input_data(input_data);
	generic_free_list(&output_list);
	return '0';
}

// to find a cell with a longer path we need to go deep into the chain so a need
// a recursive function which is going to return the color
static int get_color(long *u, long *v, new_obj_t *obj,
					 generic_list_t *output_list)
{

	for (int k = (obj->list_count - 1); k >= 0; --k) {

		// check if rect or place
		if (obj->list[k].is_rect == '1') {

			rect_obj_t *rect_obj = (rect_obj_t *)obj->list[k].rp_struct;

			if (!(*u >= *rect_obj->x && *u < (*rect_obj->w + *rect_obj->x))) {
				// at the second < cuz it index by 0
				// not the one
				continue;
			}
			// check the y aka h
			if (!(*v >= *rect_obj->y && *v < (*rect_obj->h + *rect_obj->y))) {
				// not the one
				continue;
			}

			// we find it add it to the output
			char *buffer =
				malloc(sizeof(char) *
					   350); // the name is 255 i , j coud be 19 each k aprox
							 // 18 so i will alloc 350 think is enough
			if (!buffer) {
				return -1;
			}
			snprintf(buffer, 350, "%s/%d", obj->name, k);
			generic_add_item(output_list, buffer);

			// now return the color
			return *rect_obj->col;

		} else {
			// if it is place
			place_obj_t *place_obj = (place_obj_t *)obj->list[k].rp_struct;
			probe_cell_color_t pbc = color_formula(u, v, place_obj);
			if (pbc.is_error == '1') {
				continue;
			}
			char *buffer =
				malloc(sizeof(char) *
					   350); // the name is 255 i , j coud be 19 each k aprox
							 // 18 so i will alloc 350 think is enough
			if (!buffer) {
				return -1;
			}
			snprintf(buffer, 350, "%s/%d[%ld,%ld]", obj->name, k, pbc.i, pbc.j);
			generic_add_item(output_list, buffer);
			// go deeper into the chain
			int color = get_color(&pbc.new_x, &pbc.new_y, place_obj->new_obj,
								  output_list);

			if (color == -1) {
				output_list->count--;
				free(buffer);
				return -1;
			}

			if (color) {
				// if it is other than zero we find it, we know it s the last
				// because we search by the latest
				return color;
			} else {
				output_list->count--;
				free(buffer);
			}
		}
	}
	return 0; // transparent
}

// calculate the [i,j] values from the formula in the task (5.4)
// i will return a struct with: ( i , j ) for the print , ( r , s ) to search
// the cell in the next obj or error
static probe_cell_color_t color_formula(long *u, long *v, place_obj_t *place)
{
	// using the same names as in formula

	long a = *u - *place->x;
	long b = *v - *place->y;

	if (a < 0 || b < 0) {
		return (probe_cell_color_t){0, 0, 0, 0, '1'};
	}

	long i = (*place->cols == 1) ? 0 : (a / *place->px);
	long r = a - i * *place->px;
	if (i >= *place->cols || r >= *place->new_obj->W) {
		// is error
		return (probe_cell_color_t){0, 0, 0, 0, '1'};
	}

	long j = (*place->rows == 1) ? 0 : (b / *place->py);
	long s = b - j * *place->py;
	if (j >= *place->rows || s >= *place->new_obj->H) {
		// is error
		return (probe_cell_color_t){0, 0, 0, 0, '1'};
	}

	return (probe_cell_color_t){i, j, r, s, '0'};
}
