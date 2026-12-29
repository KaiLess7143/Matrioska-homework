// Copyright Grigore Victor 315CA

#include <stdlib.h>
#include "milestone_1.h"
#include <stdio.h>

static long get_min(long a, long b)
{
	return (a > b) ? b : a;
}

static long get_max(long a, long b)
{
	return (a > b) ? a : b;
}

char run_show(input_data_t *input_data, world_t *WORLD)
{
	// check if w,h >= 1 && <=64
	if (!(*(long *)input_data->param_list[2] >= 1 &&
		  *(long *)input_data->param_list[2] <= 64 &&
		  *(long *)input_data->param_list[3] >= 1 &&
		  *(long *)input_data->param_list[3] <= 64)) {
		free_input_data(input_data);
		print_invalid_argument();
		return '2';
	}

	// check if world exist
	if (!WORLD->name || !WORLD->obj) {
		// No world
		print_no_world();
		free_input_data(input_data);
		return '2';
	}

	// cuz the max value of w,h is 64 a can allocated a matrix and init with 0
	// for .. and the iterate throw rects in the new_obj and change the color,
	// iterating will assure that the last colour will be shown

	// need to not forget that the coord are invert the cord (x,y) - x is
	// the col y - line
	long in_x = *(long *)input_data->param_list[0];
	long in_y = *(long *)input_data->param_list[1];
	long in_w = *(long *)input_data->param_list[2];
	long in_h = *(long *)input_data->param_list[3];

	// alocating matrix of short maxium value of a colour is 255 so short is
	// enough
	// the matrix dim is exactly the in_h x in_w
	short line_length = (short)in_h;
	short col_length = (short)in_w;

	short **mat = calloc(line_length, sizeof(short *));
	if (!mat) {
		free_input_data(input_data);
		return '1';
	}
	for (int i = 0; i < line_length; ++i) {
		mat[i] = calloc(col_length, sizeof(short));
		if (!mat[i]) {
			// free the allocted one and return error
			for (int j = 0; j < i; ++j) {
				free(mat[j]);
			}
			free(mat);
			free_input_data(input_data);
			return '1';
		}
	}
	// allocation done

	// now iterating throw rects list
	rect_obj_t *rect_list = WORLD->obj->list;
	for (int i = 0; i < WORLD->obj->rect_count; ++i) {
		// check rect in bound
		// rect has in: x y w h {we have more cases: 1. complety out of
		// bound, 2.partialy in, 3.totaly in}
		// calculating the intersection beetween [rx1, rx2) x [ry1, ry2) and the
		// window [in_x, in_x + in_w) x [in_y, in_y + in_h)
		long rx1 = *rect_list[i].x;
		long ry1 = *rect_list[i].y;
		long rx2 = rx1 + *rect_list[i].w;
		long ry2 = ry1 + *rect_list[i].h;

		// init the starting point strat_c is the max beetwen our starting
		// window and the rect strating point  (same for lines), but for the end
		// is the minim, it is very import that we stay in bound of the matrix

		long start_c = get_max(rx1, in_x);
		long end_c = get_min(rx2, in_x + in_w);
		long start_l = get_max(ry1, in_y);
		long end_l = get_min(ry2, in_y + in_h);

		// out of bound (no intersection)
		if (start_c >= end_c || start_l >= end_l) {
			continue;
		}

		// so in our case H - is the lines and W - is cols
		short color = (short)(*(long *)rect_list[i].col);
		for (long l = start_l; l < end_l; ++l) {
			for (long c = start_c; c < end_c; ++c) {
				// do not forget to offset for out matrix that index start from
				// 0: offset is minus the value of the window starting point
				mat[l - in_y][c - in_x] = color;
			}
		}
	}

	for (short i = 0; i < line_length; ++i) {
		for (short j = 0; j < col_length; ++j) {
			if (!mat[i][j]) {
				printf("..");
			} else {
				printf("%02x", mat[i][j]);
			}
		}
		printf("\n");
	}
	// done free matrix and input_data
	free_input_data(input_data);
	for (int i = 0; i < line_length; ++i) {
		free(mat[i]);
	}
	free(mat);
	return '0';
}

