// Copyright Grigore Victor 315CA

// I want to create a list that can store anything of a specific type, the idea
// came that i need a list to store all the new function created, rect functions
// etc.... So i will make a list with void pointers that i will cast diferent
// structs

#include "generic_list.h"
#include <stdlib.h>
#include <string.h>

void generic_init_list(generic_list_t *list, const size_t item_size)
{
	list->list = NULL;
	list->capacity = 0;
	list->count = 0;
	list->item_size = item_size;
}

int generic_add_item(generic_list_t *list, const void *item)
{
	if (list->count < list->capacity) {
		// the list has space no need for adding more space
		int index = list->item_size * list->count;
		// i need to cast to char cuz size_of(char) = 1
		char *dest = (char *)list->list + index;
		// now copy add the address
		memcpy(dest, item, list->item_size);

		list->count++;

		return 0;
	} else {

		// i need to add more space, i will incresed like on name_list 4 index
		// at once

		void *temp = malloc((list->count + 4) * list->item_size);
		if (!temp) {
			return 1;
		}
		// increse count if temp was successfully created
		list->capacity += 4;

		// copy the old list if list is not null
		if (list->list) {
			memcpy(temp, list->list, list->item_size * list->count);
		}
		int index = list->item_size * list->count;
		// add element in tmp
		char *dest = (char *)temp + index;
		// now copy add the address
		memcpy(dest, item, list->item_size);

		list->count++;

		free(list->list);
		list->list = temp;
		return 0;
	}
}

void generic_free_list(generic_list_t *list)
{
	free(list->list);
	list->list = NULL;
	list->count = 0;
}

// id is the index (if we see the normal allocation list[i]) cuz id is unique on
// every function will also be the index
void *get_item_at_index(const generic_list_t *list, const int id)
{

	if (list->count <= id || id < 0) { // out of bounds
		return NULL;
	}

	int index = list->item_size * id;
	char *dest = (char *)list->list + index;
	return dest;
}