// Copyright Grigore Victor 315CA

#ifndef WORLD_FUNC
#define WORLD_FUNC

#include "data_types.h"
#include "print_func.h"
#include "process_check_input.h"
#include "generic_list.h"

world_t *init_world(void);

char run_world(input_data_t *input_data, generic_list_t *news_list,
			   world_t *WORLD);

char check_input_world(input_data_t *T);
#endif