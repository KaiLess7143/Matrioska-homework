// Copyright Grigore Victor 315CA

// Test to see that the generic_list data structure works as intended

#include "generic_list.h"
#include <stdio.h>

// an demo struct to test
typedef struct {
	int id;
	int w;
	int h;
	const char *name;
} demo_obj_t;

int test_generic(void)
{
	// first test with an int list
	generic_list_t int_list;
	generic_init_list(&int_list, sizeof(int));

	for (int i = 0; i < 6; ++i) {
		int val = (i + 1) * 10;
		generic_add_item(&int_list, &val);
	}

	printf("Int list: %d items, capacity %d\n", int_list.count,
		   int_list.capacity);
	for (int i = 0; i < int_list.count; ++i) {
		// casting at int
		int *x = (int *)get_item_at_index(&int_list, i);
		printf("%d ", *x);
	}
	printf("\n");

	// Test out of bounds
	if (get_item_at_index(&int_list, -1) == NULL &&
		get_item_at_index(&int_list, int_list.count + 1) == NULL) {
		printf("\nOut of bounds CHECK\n\n");
	}

	generic_free_list(&int_list);

	// second test with a demo struct
	generic_list_t obj_list;
	generic_init_list(&obj_list, sizeof(demo_obj_t));

	demo_obj_t o1 = {0, 100, 50, "super"};
	demo_obj_t o2 = {1, 200, 80, "tare"};
	demo_obj_t o3 = {2, 300, 120, "tema"};
	demo_obj_t o4 = {3, 400, 160, "de"};
	demo_obj_t o5 = {4, 500, 200, "pclp)))"};

	generic_add_item(&obj_list, &o1);
	generic_add_item(&obj_list, &o2);
	generic_add_item(&obj_list, &o3);
	generic_add_item(&obj_list, &o4);
	generic_add_item(&obj_list, &o5);

	printf("Struct list: %d elemente, capacity %d \n", obj_list.count,
		   obj_list.capacity);
	for (int i = 0; i < obj_list.count; ++i) {
		demo_obj_t *obj = (demo_obj_t *)get_item_at_index(&obj_list, i);

		printf("  [index : %d] id= %d, name= %s, size= %d x %d \n", i, obj->id,
			   obj->name, obj->w, obj->h);
	}

	generic_free_list(&obj_list);

	return 0;
}
