// Copyright Grigore Victor 315CA

#include "milestone_1.h"
#include <stdio.h>
#include <stdlib.h>

int get_color(long *u, long *v, new_obj_t *obj, generic_list_t *output_list);

static probe_cell_color_t color_formula(long *u, long *v, place_obj_t *place);

static void calculate_invers(long u_default, long v_default, long w, long h,
							 long o, long *u_out, long *v_out);

static void rotate_frame(long *W, long *H, long *o);

void calculate_coord_with_period(world_t *WORLD, long *tx, long *ty, long *rx,
								 long *ry)
{
	if (WORLD->Px != 0) {
		// i have this formula from the task: X = tx *px + rx, where i can get
		// the tile and also the real cord cuz tx = [ X / px ], rx = X % px so i
		// have the tile and the real cord are: rx (same for Y), also from here
		// i know if cord fall outside so i can also return 0 if its the case
		// so after some reasearch i understand that % in C is actual name is
		// "reminder" so can be negative, so i need to implement the euclidian
		// division (and in this case is better to prelucated each period
		// separately)
		*tx = *rx / WORLD->Px;
		*rx = *rx % WORLD->Px;
		if (*rx < 0) { // make the rest euclidian [0,p-1]
			*rx += WORLD->Px;
			(*tx)--;
		}
	}

	// now same for Py
	if (WORLD->Py != 0) {
		*ty = *ry / WORLD->Py;
		*ry = *ry % WORLD->Py;
		if (*ry < 0) { // make the rest euclidian [0,p-1]
			*ry += WORLD->Py;
			(*ty)--;
		}
	}
}

char run_probe(input_data_t *input_data, world_t *WORLD)
{

	if (!WORLD->name || !WORLD->obj) {
		// No world
		print_no_world();
		free_input_data(input_data);
		return '2'; // 2 cuz its consider to be an error
	}

	// if the world has period i need to move coord to the base and then just
	// check normally, i need to make a copy of x,y from param in order to get
	// the real cord if the world has periods
	long tx = 0, ty = 0;
	long rx = *(long *)input_data->param_list[0];
	long ry = *(long *)input_data->param_list[1];

	// make it a function to calculate to also use it in show and render
	calculate_coord_with_period(WORLD, &tx, &ty, &rx, &ry);

	// check if the coord are in frame also if it have period here it will apear
	// if its in transparent band
	new_obj_t *obj = WORLD->obj;
	if (!(rx >= 0 && rx < *obj->content->W && ry >= 0 &&
		  ry < *obj->content->H)) {
		print_probe_success(0, 0, 0, NULL); // just print 0 with cthe color
		free_input_data(input_data);
		return '0';
	}
	// now find or not the cell
	generic_list_t output_list;
	generic_init_list(&output_list, sizeof(char *));
	int color = get_color(&rx, &ry, obj, &output_list);

	if (color == -1) {
		free_input_data(input_data);
		generic_free_list(&output_list);
		return '1';
	}

	if (color) {
		print_probe_success(color, tx, ty, &output_list);
	} else {
		// if we are here we not found the cell so 0
		print_probe_success(0, 0, 0, NULL); // just print 0 with cthe color
	}
	free_input_data(input_data);
	for (int i = 0; i < output_list.count; ++i) {
		char *s = *(char **)get_item_at_index(&output_list, i);
		free(s);
	}
	generic_free_list(&output_list);
	return '0';
}

// to find a cell with a longer path we need to go deep into the chain so a need
// a recursive function which is going to return the color
int get_color(long *u, long *v, new_obj_t *obj, generic_list_t *output_list)
{

	for (int k = (obj->content->list_count - 1); k >= 0; --k) {

		// check if rect or place
		if (obj->content->list[k].is_rect == '1') {

			rect_obj_t *rect_obj =
				(rect_obj_t *)obj->content->list[k].rp_struct;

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
			if (output_list) { // i use the probe in show so output can be NULL
							   // so if it is that means is show otherwise is
							   // call from probe
				char *buffer =
					malloc(sizeof(char) *
						   350); // the name is 255 i , j coud be 19 each k
								 // aprox 18 so i will alloc 350 think is enough
				if (!buffer) {
					return -1;
				}
				snprintf(buffer, 350, "%s/%d", obj->name, k + 1);
				generic_add_item(output_list, &buffer);
			}

			// now return the color
			return *rect_obj->col;

		} else {
			// if it is place
			place_obj_t *place_obj =
				(place_obj_t *)obj->content->list[k].rp_struct;
			probe_cell_color_t pbc = color_formula(u, v, place_obj);
			if (pbc.is_error == '1') {
				continue;
			}
			char *buffer = NULL;

			if (output_list) {
				buffer =
					malloc(sizeof(char) *
						   350); // the name is 255 i , j coud be 19 each k
								 // aprox 18 so i will alloc 350 think is enough
				if (!buffer) {
					return -1;
				}
				snprintf(buffer, 350, "%s/%d[%ld,%ld]", obj->name, k + 1, pbc.i,
						 pbc.j);
				generic_add_item(output_list, &buffer);
			}
			// go deeper into the chain
			int color = get_color(&pbc.new_x, &pbc.new_y, place_obj->new_obj,
								  output_list);

			if (color == -1) {
				if (output_list) {
					output_list->count--;
					free(buffer);
				}
				return -1;
			}
			if (color) {
				// if it is other than zero we find it, we know it s the last
				// because we search by the latest
				return color;
			}
			if (output_list) {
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

	// need to get the W,H with the rotation to calculate and then revert to the
	// normal coord

	long child_W = *place->new_obj->content->W;
	long child_H = *place->new_obj->content->H;
	// same function call like in place_impl (just copy-paste to avoid headers
	// loop its easier for just a function)
	rotate_frame(&child_W, &child_H, place->o);

	long i = (*place->cols == 1) ? 0 : (a / *place->px);
	long r = a - i * *place->px;
	if (i >= *place->cols || r >= child_W) {
		// is error
		return (probe_cell_color_t){0, 0, 0, 0, '1'};
	}

	long j = (*place->rows == 1) ? 0 : (b / *place->py);
	long s = b - j * *place->py;
	if (j >= *place->rows || s >= child_H) {
		// is error
		return (probe_cell_color_t){0, 0, 0, 0, '1'};
	}
	// now just rotate to the original form
	long origin_r, origin_s;
	calculate_invers(r, s, *place->new_obj->content->W,
					 *place->new_obj->content->H, *place->o, &origin_r,
					 &origin_s); // so the r , s are the coord with the rotation
								 // , W,H are the child normal positon
	return (probe_cell_color_t){i, j, origin_r, origin_s, '0'};
}

static void calculate_invers(long u_default, long v_default, long w, long h,
							 long o, long *u_out, long *v_out)
{
	// helper to calculate de invers (u',v') - > (u,v)
	switch (o) {
	case 0: // default
		*u_out = u_default;
		*v_out = v_default;
		break;
	case 1: // rotation 90
		*u_out = v_default;
		*v_out = h - 1 - u_default;
		break;
	case 2: // rotation 180
		*u_out = w - 1 - u_default;
		*v_out = h - 1 - v_default;
		break;
	case 3: // rotation 270
		*u_out = w - 1 - v_default;
		*v_out = u_default;
		break;
	case 4: // mirroring
		*u_out = w - 1 - u_default;
		*v_out = v_default;
		break;
	case 5: // mirroring than 90
		*u_out = w - 1 - v_default;
		*v_out = h - 1 - u_default;
		break;
	case 6: // mirroring than 180
		*u_out = u_default;
		*v_out = h - 1 - v_default;
		break;
	case 7: // mirroring than 270
		*u_out = v_default;
		*v_out = u_default;
		break;
	}
}

static void rotate_frame(long *W, long *H, long *o)
{
	if (*o == 0 || *o == 2 || *o == 4 || *o == 6) {
		return; // W,H remain the same
	} else {
		// swap values
		long tmp = *W;
		*W = *H;
		*H = tmp;
	}
}