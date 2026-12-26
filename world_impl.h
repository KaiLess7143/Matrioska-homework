// Copyright Grigore Victor 315CA

#ifndef WORLD_FUNC
#define WORLD_FUNC

#include "milestone_1.h"
#include "generic_list.h"

typedef struct {

	char *name;		// pointer to the name of the root
	long Px, Py;	// the periods
	new_obj_t *obj; // this is the pointer to the root of the new_object, for
					// the probe it will be more easily to acess the rects
					// (hopefully on further task i do not need to change it )
} world_t;

world_t *init_world(void);

char run_world(input_data_t *input_data, generic_list_t *news_list,
			   world_t *WORLD);

#endif