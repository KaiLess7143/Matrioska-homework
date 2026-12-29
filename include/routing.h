// Copyright Grigore Victor 315CA

#ifndef ROUTE_INIT
#define ROUTE_INIT

#include "data_types.h"

char route_and_run_command_by_name(input_data_t *data, dependencies_t *DEP);

dependencies_t get_dependencies(void);

void FREE_ALL(generic_list_t **lists);

#endif