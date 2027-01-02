// Copyright Grigore Victor

// The definiton of all functions that is required for M1

#ifndef MILESTONE_1_H
#define MILESTONE_1_H

#include "data_types.h"
#include "generic_list.h"
#include "print_func.h"
#include "name_list.h"
#include "process_check_input.h"

// New definitions

char create_new(
	char *name, long *W, long *H,
	generic_list_t *
		list_of_new_elems); // returns value: '0' - all good, '1' -
							// unknown error, '2' - name taken / invalid command

void free_name_list(void);

void free_news_pointer_list(
	generic_list_t
		*list); // this function needs to free the pointer that store the params
				// in the generic list, the free function in generic list free
				// the the pointer that points to the list o pointer, that point
				// at different structure (so i need to free thoose structure
				// depens on the various params )

char run_new(input_data_t *input_data, generic_list_t *news_list);

int get_new_id(int is_load);

void *init_name_list();

void free_new_obj(new_obj_t *obj);
// ...................................................................

// RECT definitions
char run_rect(input_data_t *input_data, generic_list_t *news_list);

int get_rect_place_id(void);

// ...................................................................

// INFO definitions
char run_info(input_data_t *input_data, generic_list_t *news_list);

// ...................................................................

// PROBE definitions
char run_probe(input_data_t *input_data, world_t *WORLD);

int get_color(long *u, long *v, new_obj_t *obj, generic_list_t *output_list);

void calculate_coord_with_period(world_t *WORLD, long *tx, long *ty, long *rx,
								 long *ry);

// ...................................................................

// SHOW definitions
char run_show(input_data_t *input_data, world_t *WORLD);

// ...................................................................

void free_input_data(input_data_t *T);

#endif
