// Copyright Grigore Victor 315CA

// Test to see that the name_list data structure work as intended

#include "name_list.h"
#include <stdio.h>

int test_name()
{
	// initialez the list
	name_list_t test_name_list;
	init_list(&test_name_list);

	// adding some names init
	add_name_to_list(&test_name_list, "casa");
	add_name_to_list(&test_name_list, "usa");
	add_name_to_list(&test_name_list, "tema");
	add_name_to_list(&test_name_list, "pclp");
	add_name_to_list(&test_name_list, "foarte");
	add_name_to_list(&test_name_list, "tare");

	// printing list
	for (int i = 0; i < test_name_list.count; ++i) {
		printf("%s ", test_name_list.list[i]);
	}

	// remove element
	remove_name_from_the_list(&test_name_list, "foarte");
	printf("\n");
	for (int i = 0; i < test_name_list.count; ++i) {
		printf("%s ", test_name_list.list[i]);
	}

	// check if name unique working
	if (add_name_to_list(&test_name_list, "pclp") == 2) {
		printf("\nName taken\n");
	}

	free_list(&test_name_list);

	return 0;
}
