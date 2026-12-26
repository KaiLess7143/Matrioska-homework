// Copyright Grigore Victor 315CA

// I want to create a list that can store anything of a specific type, the idea
// came that i need a list to store all the new function created, rect functions
// etc.... So i will make a list with void pointers that i will cast diferent
// structs (its the same text as in *.c)

#include <stdlib.h> // to include the size_t

#ifndef GENERIC_LIST
#define GENERIC_LIST

typedef struct {

	void *list; // i want to learn more so i will make it a continues list
	int count;
	int capacity;
	size_t item_size; // so i need the item size to get each element

} generic_list_t;

void generic_init_list(generic_list_t *list, const size_t item_size);

int generic_add_item(generic_list_t *list, const void *item);

void generic_free_list(generic_list_t *list);

void *get_item_at_index(generic_list_t *list, const int id);

#endif