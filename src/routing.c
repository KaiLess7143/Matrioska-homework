// Copyright Grigore Victor 315CA

#include "process_check_input.h"
#include "milestone_1.h"
#include "generic_list.h"
#include <string.h>
#include "world_impl.h"
#include "routing.h"
#include "place_impl.h"

static generic_list_t **init_all_generic_list(void);

// this is the "head" will call the run command for each functions
char route_and_run_command_by_name(input_data_t *data, dependencies_t *DEP)
{

	// Now i am sure that all the pramas are ok an stored on the heap so
	// my idea is to work from now on with just pointerst to this values

	char return_value = '0';
	if (strcmp(data->name, "NEW") == 0) {
		return_value = run_new(data, DEP->lists[0]);
	} else if (strcmp(data->name, "RECT") == 0) {
		return_value = run_rect(data, DEP->lists[0]);
	} else if (strcmp(data->name, "PLACE") == 0) {
		return_value = run_place(data, DEP->lists[0]);
	} else if (strcmp(data->name, "ERASE") == 0) {
		return_value = run_erase(data, DEP->lists[0]);
	} else if (strcmp(data->name, "INFO") == 0) {
		return_value = run_info(data, DEP->lists[0]);

	} else if (strcmp(data->name, "PROBE") == 0) {
		return_value = run_probe(data, DEP->WORLD);
	} else if (strcmp(data->name, "ALIAS") == 0) {
		return_value = run_alias(data, DEP->lists[0]);
	} else if (strcmp(data->name, "SHALLOW") == 0) {
		return_value = run_shallow(data, DEP->lists[0]);
	} else if (strcmp(data->name, "DEEP") == 0) {
		return_value = run_deep(data, DEP->lists[0]);
	} else if (strcmp(data->name, "DROP") == 0) {
		return_value = run_drop(data, DEP->lists[0], DEP->WORLD);
	} else if (strcmp(data->name, "WORLD") == 0) {
		return_value = run_world(data, DEP->lists[0], DEP->WORLD);
	} else if (strcmp(data->name, "SHOW") == 0) {
		return_value = run_show(data, DEP->WORLD);
	} else if (strcmp(data->name, "RENDER") == 0) {
		return_value = run_render(data, DEP->WORLD);
	} else if (strcmp(data->name, "SAVE") == 0) {
		return_value = run_save(data, DEP->lists[0], DEP->WORLD);
	} else if (strcmp(data->name, "LOAD") == 0) {
		return_value = run_load(data, DEP->lists[0], DEP->WORLD, DEP);
	} else if (strcmp(data->name, "PEEK") == 0) {
		return_value = run_peek(data);
	}
	if (return_value != '2') {
		free(data->name); // the key-name
		free(data->param_list);
	}
	return return_value;
}

dependencies_t get_dependencies(void)
{
	generic_list_t **lists = init_all_generic_list();
	world_t *WORLD = init_world();
	return (dependencies_t){lists, WORLD};
}

static generic_list_t **
init_all_generic_list(void) // al the list are initialized and the are store in
							// order from the route (ex 0 - NEW , 1 - RECT, etc
							// ) it depends now if a need for all of them
{
	static char init = '0';
	static generic_list_t news_list;
	static generic_list_t *lists[1];

	if (init == '0') {
		init = '1';
		generic_init_list(&news_list, sizeof(new_obj_t *));
		lists[0] = &news_list;
	}

	return lists;
}

void NEW_FREE(generic_list_t *news_list) // the functions that free the news
										 // list and the name call at the end
{
	free_name_list(); // for new
	free_news_pointer_list(news_list);
	generic_free_list(news_list);
}

void FREE_ALL(generic_list_t **lists)
{
	NEW_FREE(lists[0]);
}
