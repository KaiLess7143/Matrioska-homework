// Copyright Grigore Victor 315CA

#include "place_impl.h"
#include "milestone_1.h"
#include <string.h>

char run_drop(input_data_t *input_data, generic_list_t *news_list,
			  world_t *WORLD)
{
	// check the name as in erase_peek
	char *name = input_data->param_list[0];
	int id = -1; // unitialized
	new_obj_t *obj = NULL;
	for (int i = 0; i < news_list->count; ++i) {
		obj = *(new_obj_t **)get_item_at_index(news_list, i);
		if (strcmp(name, obj->name) == 0) {
			id = i; // find the match and break
			break;
		}
	}
	// name not found
	if (id == -1) {
		print_name_not_found(name);
		free_input_data(input_data);
		return '2'; // just continue
	}

	// check not in use (WORLD)
	if (WORLD->obj && strcmp(WORLD->obj->name, name) == 0) {
		print_def_in_use();
		free_input_data(input_data);
		return '2';
	}

	// check not in use (referenced by another object by PLACE)
	for (int i = 0; i < news_list->count; ++i) {
		new_obj_t *other = *(new_obj_t **)get_item_at_index(news_list, i);
		if (other == obj) {
			continue;
		}
		for (int k = 0; k < other->content->list_count; ++k) {
			if (other->content->list[k].is_rect == '0') {
				place_obj_t *p =
					(place_obj_t *)other->content->list[k].rp_struct;
				if (p->new_obj == obj) {
					print_def_in_use();
					free_input_data(input_data);
					return '2';
				}
			}
		}
	}

	// remove name from name_list so it can be reused
	name_list_t *name_list = init_name_list();
	remove_name_from_the_list(name_list, name);
	int is_shared = (obj->content->shared - 1) ? 1 : 0;
	print_drop_success(name, obj->content->cid, is_shared);

	free(obj->name);
	free_new_obj(obj);
	free(obj);

	// override element, i need to change the pointers
	for (int i = id; i < news_list->count - 1; ++i) {
		new_obj_t **curr = (new_obj_t **)get_item_at_index(news_list, i);
		new_obj_t **next = (new_obj_t **)get_item_at_index(news_list, i + 1);
		*curr = *next;
	}
	news_list->count--;

	free_input_data(input_data);
	return '0';
}