// Copyright Grigore Victor 315CA

#include "place_impl.h"
#include <stdio.h>

char run_render(input_data_t *input_data, world_t *WORLD)
{

	// check argumets
	if (*(long *)input_data->param_list[2] < 1 ||
		*(long *)input_data->param_list[2] > 1024) {
		print_invalid_argument();
		free_input_data(input_data);
		return '2';
	}
	if (*(long *)input_data->param_list[3] < 1 ||
		*(long *)input_data->param_list[3] > 1024) {
		print_invalid_argument();
		free_input_data(input_data);
		return '2';
	}
	if (*(long *)input_data->param_list[4] < 1) {
		print_invalid_argument();
		free_input_data(input_data);
		return '2';
	}

	// check if world exist
	if (!WORLD->name || !WORLD->obj) {
		// No world
		print_no_world();
		free_input_data(input_data);
		return '2';
	}

	// try oppenig the print file
	FILE *file =
		fopen((char *)input_data->param_list[5], "wb"); // w - write b - binary

	if (!file) {
		// error in oppening the file
		print_error_on_file_oppening((char *)input_data->param_list[5]);
		free_input_data(input_data);
		return '2';
	}

	// write the header into the file then the window
	// MTW1  X Y pas w h (as int)
	fwrite("MTW1", sizeof(char) * 4, 1, file);
	fwrite((long *)input_data->param_list[0], sizeof(long), 1, file);
	fwrite((long *)input_data->param_list[1], sizeof(long), 1, file);
	fwrite((long *)input_data->param_list[4], sizeof(long), 1, file);
	int w = (int)(*(long *)input_data->param_list[2]);
	int h = (int)(*(long *)input_data->param_list[3]);
	// convert to int
	fwrite(&w, sizeof(int), 1, file);
	fwrite(&h, sizeof(int), 1, file);

	// now using probe print in render the col
	long in_x = *(long *)input_data->param_list[0];
	long in_y = *(long *)input_data->param_list[1];
	long step = *(long *)input_data->param_list[4];
	for (int r = 0; r < h; ++r) {
		for (int c = 0; c < w; ++c) {
			// same logic as in showe but now using the step formula from the
			// task
			long tx = 0, ty = 0;
			long rx = in_x + (long)c * step;
			long ry = in_y + (long)r * step;

			calculate_coord_with_period(WORLD, &tx, &ty, &rx, &ry);

			unsigned char pixel = 0;
			if (rx >= 0 && rx < *WORLD->obj->content->W && ry >= 0 &&
				ry < *WORLD->obj->content->H) { // check bounds
				pixel = (unsigned char)get_color(&rx, &ry, WORLD->obj, NULL);
			}

			fwrite(&pixel, sizeof(unsigned char), 1, file);
		}
	}

	print_render_success((char *)input_data->param_list[5], w, h);
	free_input_data(input_data);
	fclose(file);
	return '0';
}