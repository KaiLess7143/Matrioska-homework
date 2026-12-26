// Copyright Grigore Victor 315CA

#ifndef ROUTE_INIT
#define ROUTE_INIT

#include "generic_list.h"
#include "process_check_input.h"
#include "world_impl.h"

typedef struct {
	// the struct to not aglomerate the function params. Pointer to the
	// structure that are initialized at start and need them until the end

	generic_list_t **lists;
	world_t *WORLD;

} dependencies_t;

char route_and_run_command_by_name(input_data_t *data, dependencies_t *DEP);

dependencies_t get_dependencies(void);

void FREE_ALL(generic_list_t **lists);

#endif