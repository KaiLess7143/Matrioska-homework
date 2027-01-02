// Copyright Grigore Victor 315CA

// It seems that the world would play a big role in the task
// my conclusions are that the world shoulb be init first and stay up until the
// program end, it has the bigger priority

#include <string.h>
#include <stdio.h>
#include "world_impl.h"

world_t *init_world(void)
{
	static int initalized = 0;
	static world_t WORLD;
	if (!initalized) {
		WORLD.name = NULL;
		WORLD.Px = 0;
		WORLD.Py = 0;
		WORLD.obj = NULL;
		initalized = 1;
	} else {
		printf("INIT WORLD CALLED AGAIN\n");
		return &WORLD;
		// this function should only be called at START of the program, i
		// implemented this to be sure i don t call it again but if i do it will
		// have no effects (i think its good practice)
	}

	return &WORLD;
}

static void change_world(world_t *WORLD, char *name, long Px, long Py,
						 new_obj_t *obj)
{
	// this function just change the world params, i assume the checking on
	// params is already done
	WORLD->name = name;
	WORLD->Px = Px;
	WORLD->Py = Py;
	WORLD->obj = obj;
}

char run_world(input_data_t *input_data, generic_list_t *news_list,
			   world_t *WORLD)
{
	// check the name in news list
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

	if (id == -1 || !obj) {
		print_name_not_found(name);
		free_input_data(input_data);
		return '2';
	}

	// need to cheeck when i get there the period if its good
	long px = *(long *)input_data->param_list[1];
	long py = *(long *)input_data->param_list[2];

	if (px != 0 && px < *obj->content->W) {
		print_invalid_period();
		free_input_data(input_data);
		return '2';
	}

	if (py != 0 && py < *obj->content->H) {
		print_invalid_period();
		free_input_data(input_data);
		return '2';
	}

	// if we have found the name the period is good change the world
	change_world(WORLD, obj->name, *(long *)input_data->param_list[1],
				 *(long *)input_data->param_list[2], obj);

	// free the input data the name is store arleady in the new_obj
	free_input_data(input_data);

	print_world_success(WORLD->name, &WORLD->Px, &WORLD->Py);

	return '0';
}
