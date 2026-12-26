// Copyright Grigore Victor 315CA

#include "generic_list.h"
#include "process_check_input.h"

#ifndef ROUTE_INIT
#define ROUTE_INIT

char route_and_run_command_by_name(input_data_t *data, generic_list_t **lists);

generic_list_t **init_all_generic_list(void);

void FREE_ALL(generic_list_t **lists);

#endif