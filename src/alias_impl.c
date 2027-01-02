// Copyright Grigore Victor 315CA

#include "place_impl.h"
#include <string.h>

char run_alias(input_data_t *input_data, generic_list_t *news_list)
{
	// check error
	new_obj_t *src_obj =
		alias_shallow_deep_check_for_error(news_list, input_data);
	if (!src_obj) {
		return '2';
	}

	// make the alias give it a new id the name is unique but the same
	// pointer of content as the source, at this point i need to make the
	// get_id() from new public
	name_list_t *name_list =
		init_name_list(); // if we bypass the new i need to add the name in the
						  // list so new has both id and name list now public (i
						  // should make a .c with just helpers )
	if (add_name_to_list(name_list, (char *)input_data->param_list[1]) != 0) {
		// fallback in case of error
		print_unknow_err("run_alias");
		free_input_data(input_data);
		return '1';
	}
	int id = get_new_id(0);
	// now added to the news_list we can bypass the news_create functions by
	// adding directly to the list
	new_obj_t *alias_new = malloc(sizeof(new_obj_t));
	if (!alias_new) {
		remove_name_from_the_list(name_list, (char *)input_data->param_list[1]);
		print_unknow_err("run_alias");
		free_input_data(input_data);
		return '1';
	}
	alias_new->name = input_data->param_list[1];
	alias_new->id = id;
	alias_new->content = src_obj->content;

	src_obj->content->shared++; // increse the share

	if (generic_add_item(news_list, &alias_new)) {
		// fallback in case of error
		src_obj->content->shared--;
		free(alias_new);
		remove_name_from_the_list(name_list, (char *)input_data->param_list[1]);
		print_unknow_err("run_alias");
		free_input_data(input_data);
		return '1';
	}
	print_copy_success(alias_new->name, alias_new->id, alias_new->content->cid);
	free(input_data->param_list[0]);
	// just the source name the alias name is transfer
	return '0';
}

new_obj_t *alias_shallow_deep_check_for_error(generic_list_t *news_list,
											  input_data_t *input_data)
{
	new_obj_t *src_obj = NULL;
	for (int i = 0; i < news_list->count; ++i) {
		new_obj_t *obj = *(new_obj_t **)get_item_at_index(news_list, i);
		if (strcmp((char *)input_data->param_list[0], obj->name) == 0) {
			src_obj = obj;
			break;
		}
	}

	if (!src_obj) {
		print_name_not_found((char *)input_data->param_list[0]);
		free_input_data(input_data);
		return NULL;
	}

	// 2. check the alias name is unique
	for (int i = 0; i < news_list->count; ++i) {
		new_obj_t *obj = *(new_obj_t **)get_item_at_index(news_list, i);
		if (strcmp((char *)input_data->param_list[1], obj->name) == 0) {
			print_name_taken((char *)input_data->param_list[1]);
			free_input_data(input_data);
			return NULL;
		}
	}

	return src_obj;
}
