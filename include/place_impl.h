// Copyright Grigore Victor 315CA

#ifndef PLACE_IMPL_H
#define PLACE_IMPL_H

#include "data_types.h"
#include "generic_list.h"
#include "print_func.h"
#include "process_check_input.h"
#include "milestone_1.h"
#include <stdint.h>
#include <stdio.h>

char run_place(input_data_t *input_data, generic_list_t *news_list);
char run_render(input_data_t *input_data, world_t *WORLD);
char run_alias(input_data_t *input_data, generic_list_t *news_list);

new_obj_t *alias_shallow_deep_check_for_error(generic_list_t *news_list,
											  input_data_t *input_data);

char run_shallow(input_data_t *input_data, generic_list_t *news_list);

void copy_new_content(new_content_t *scr_content, new_content_t *copy_content);

char run_deep(input_data_t *input_data, generic_list_t *news_list);

char run_erase(input_data_t *input_data, generic_list_t *news_list);

char run_drop(input_data_t *input_data, generic_list_t *news_list,
			  world_t *WORLD);

char run_save(input_data_t *input_data, generic_list_t *news_list,
			  world_t *WORLD);

char run_load(input_data_t *input_data, generic_list_t *news_list,
			  world_t *WORLD, dependencies_t *DEP);

char read_antent(char *file_type, int32_t *N, int32_t *M, int32_t *next_id,
				 int32_t *world_id, long *px, long *py, FILE *file);

char run_peek(input_data_t *input_data);
#endif