// Copyright Grigore Victor 315CA

#include <stdlib.h>
#include "milestone_1.h"
#include <stdio.h>

/*
static long get_min(long a, long b)
{
	return (a > b) ? b : a;
}

static long get_max(long a, long b)
{
	return (a > b) ? a : b;
}

*/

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
	// after adding place i realized that i could just use probe for each sell
	// to get the color cuz probe searc in order so i know is the real color and
	// with place that can extend in depth it will be more timeconsuming to
	// iterate throw all of them

	for (long i = in_y; i < in_y + in_h; ++i) {
		for (long j = in_x; j < in_x + in_w; ++j) {
			long tx = 0, ty = 0;
			long rx = j; // x = col
			long ry = i; // y = line

			calculate_coord_with_period(WORLD, &tx, &ty, &rx, &ry);

			if (rx < 0 || rx >= *WORLD->obj->content->W || ry < 0 ||
				ry >= *WORLD->obj->content->H) {
				continue; // fallback
			}

			short color = get_color(&rx, &ry, WORLD->obj, NULL);
			mat[i - in_y][j - in_x] = color;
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
