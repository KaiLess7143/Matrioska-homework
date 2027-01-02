// Copyright Grigore Victor 315CA

// i want to create a reusable list for storing the name to validate if the name
// is unique

#include <stdlib.h>
#include <string.h>
#include "name_list.h"

void init_list(name_list_t *list)
{
	list->list = NULL;
	list->count = 0;
	list->capacity = 0;
}
// func return: 0 - no error , 1 - error, 2 - name taken error
int add_name_to_list(
	name_list_t *list,
	char *name) // name should be at this point an allocated string in the heap
{

	// THE FUNCTION CHECK_IF_NAME_IS_UNIQUE SHOULD HAVE BEEN RUN BEFORE CALL
	// THIS FUNCTION
	if (check_if_name_is_unique(list, name) != -1) {
		return 2; // name taken error
	}

	// check if we have space in list
	if (list->count < list->capacity) {
		// we have space so we increase the count and add the name
		list->list[list->count] = name;
		list->count++;

		return 0; // no error has occured
	} else {
		// the capacity is full or it has no elemets (default state)
		// we increase capacity by 4 elements  (i think its better to
		// incresed by 4 because i don t want to realloc every time)

		// realloc with a temp to avoid memory leak in case of error
		char **temp = malloc((list->capacity + 4) * sizeof(char *));
		if (!temp) {
			// malloc failed return error
			free(name);
			return 1;
		}

		list->capacity += 4; // temp has worked so we increase the capacity

		if (list->list) { // the list need to have sth init
			memcpy(temp, list->list, sizeof(char *) * list->count);
		}

		// at this point we have the new list in temp we add the name in
		// temp then copy into list and free the list

		temp[list->count] = name;
		list->count++;

		free(list->list);  // free the older list
		list->list = temp; // update the new list
		return 0;		   // done =)
	}
}

void free_list(name_list_t *list)
{
	// free every name on the list
	for (int i = 0; i < list->count; ++i) {
		free(list->list[i]);
	}

	// free the list
	free(list->list);
	list->list = NULL;
	list->count = 0;
	list->capacity = 0;
}

// the function return: -1 - if element is unique, i - the index where is the
// same name
int check_if_name_is_unique(name_list_t *list, char *name)
{
	if (!list->list) {
		return -1; // list has no elemets so for sure it is unique
	} else {
		for (int i = 0; i < list->count; ++i) {
			if (strcmp(list->list[i], name) == 0) {
				return i; // string are equal, return the index of the equal
						  // string
			}
		}
		return -1;
	}
}

int remove_name_from_the_list(name_list_t *list, char *name)
{

	int index =
		check_if_name_is_unique(list, name); // smart reuse of the function

	if (index == -1) {
		// TO DO: name not found, idk at this moment if i need to print the
		// actual hm error
		return 1; // error
	} else {

		// free(list->list[index]); // free the remove name (not anymore i will
		// double free if i did this here it will free the input data)
		for (int i = index; i < list->count - 1; ++i) {
			list->list[i] = list->list[i + 1];
		}
		list->count--;
		return 0; // We just override the name, and decrese the count
	}
}
