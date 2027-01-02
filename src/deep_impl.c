// Copyright Grigore Victor 315CA

#include "place_impl.h"
#include <string.h>
#include <stdio.h>

static int qsort_comp(const void *a, const void *b);

static void collect_obj(new_obj_t *obj, generic_list_t *copy_news_list);

static int is_duplicate(generic_list_t *objs, char *name);

static int is_name_taken(name_list_t *names, char *name);

char run_deep(input_data_t *input_data, generic_list_t *news_list)
{

	// first check the classic error as in alias and shallow
	new_obj_t *src_obj =
		alias_shallow_deep_check_for_error(news_list, input_data);

	if (!src_obj) {
		return '2';
	}

	// now go to the source chain of places and add every obj that is place to
	// copy, i store it in a generic list than i need to sort it check for name
	// takens

	generic_list_t copy_news_list;
	generic_init_list(&copy_news_list, sizeof(new_obj_t *));

	collect_obj(src_obj,
				&copy_news_list); // get all the obj recursively from the places

	// now we need to sort the list i will use qsort() from <stdlib.h> cuz my
	// generic list in a simple vector with a size
	// from cppreference: void qsort( void* ptr, size_t count, size_t size, int
	// (*comp)(const void*, const void*) ); i just need to create the comp

	qsort(copy_news_list.list, copy_news_list.count, copy_news_list.item_size,
		  qsort_comp);

	name_list_t *names = init_name_list();

	// now generate the new names check, after that we can copy i cannot do it
	// in the same for cuz i will print on screen and if its a error in the
	// middle i cannot delete the text already printed
	char *new_base = (char *)input_data->param_list[1]; // the deep name base

	for (int i = 0; i < copy_news_list.count; ++i) {
		new_obj_t *obj = *(new_obj_t **)get_item_at_index(&copy_news_list, i);
		// alloc a string to generate the new name, using snprintf like in probe
		size_t len = strlen(new_base) + 1 + strlen(obj->name) + 1;
		char *gen_name = malloc(len);
		snprintf(gen_name, len, "%s.%s", new_base, obj->name);

		if (is_name_taken(names, gen_name)) {
			print_name_taken(gen_name);
			free(gen_name);
			free_input_data(input_data);
			generic_free_list(&copy_news_list);
			return '2';
		}
		free(gen_name);
	}

	new_obj_t **created = NULL; // list to store the new create object to then
								// assigned them to the corect palces
	if (copy_news_list.count > 0) {
		created = malloc(sizeof(new_obj_t *) * copy_news_list.count);
	}

	for (int i = 0; i < copy_news_list.count; ++i) {
		new_obj_t *obj = *(new_obj_t **)get_item_at_index(&copy_news_list, i);

		size_t len = strlen(new_base) + 1 + strlen(obj->name) + 1;
		char *gen_name = malloc(len);
		snprintf(gen_name, len, "%s.%s", new_base, obj->name);
		add_name_to_list(names, gen_name);

		// copy content as in shallow
		int id = get_new_id(0);
		new_content_t *copy_content = NULL;
		// check to not have already copied for an alias

		for (int j = 0; j < i; ++j) {
			new_obj_t *old_dep =
				*(new_obj_t **)get_item_at_index(&copy_news_list, j);
			if (old_dep->content == obj->content) {
				copy_content = created[j]->content;
				copy_content->shared++;
				break;
			}
		}

		if (!copy_content) {
			copy_content = malloc(sizeof(new_content_t));
			copy_content->cid = id;
			copy_new_content(obj->content, copy_content);

			// now need to reassing the new copies to the place
			for (int k = 0; k < copy_content->list_count; ++k) {
				if (copy_content->list[k].is_rect == '0') {
					place_obj_t *p =
						(place_obj_t *)copy_content->list[k].rp_struct;
					for (int j = 0; j < i; ++j) {
						new_obj_t *old_dep = *(new_obj_t **)get_item_at_index(
							&copy_news_list, j);
						// this work cuz it is the vector is sort otherwise we
						// could not have been sure that we find the place at
						// this moment
						if (strcmp(p->component_name, old_dep->name) == 0) {
							p->new_obj = created[j];
							p->component_name = created[j]->name;
							break;
						}
					}
				}
			}
		}

		// add the new_copy to the all list
		new_obj_t *copy_obj = malloc(sizeof(new_obj_t));
		copy_obj->name = gen_name;
		copy_obj->id = id;
		copy_obj->content = copy_content;
		generic_add_item(news_list, &copy_obj);
		created[i] = copy_obj;

		print_copy_success(gen_name, id, copy_content->cid);
	}

	// same code but for the main copy of src
	add_name_to_list(names, new_base);
	int src_id = get_new_id(0);
	new_content_t *src_copy_content = malloc(sizeof(new_content_t));
	src_copy_content->cid = src_id;
	copy_new_content(src_obj->content, src_copy_content);

	for (int k = 0; k < src_copy_content->list_count; ++k) {
		if (src_copy_content->list[k].is_rect == '0') {
			place_obj_t *p = (place_obj_t *)src_copy_content->list[k].rp_struct;
			for (int j = 0; j < copy_news_list.count; ++j) {
				new_obj_t *old_dep =
					*(new_obj_t **)get_item_at_index(&copy_news_list, j);
				if (strcmp(p->component_name, old_dep->name) == 0) {
					p->new_obj = created[j];
					p->component_name = created[j]->name;
					break;
				}
			}
		}
	}

	new_obj_t *final_obj = malloc(sizeof(new_obj_t));
	final_obj->name = new_base;
	final_obj->id = src_id;
	final_obj->content = src_copy_content;
	generic_add_item(news_list, &final_obj);
	print_copy_success(new_base, src_id, src_id);

	free(created);
	generic_free_list(&copy_news_list);
	free(input_data->param_list[0]);
	return '0';
}

static int qsort_comp(const void *a, const void *b)
{
	// cast to our data type
	new_obj_t *new_a = *(new_obj_t **)a;
	new_obj_t *new_b = *(new_obj_t **)b;
	// assceding sort by cid then id
	// using the shortcut
	if (new_a->content->cid != new_b->content->cid) {
		return new_a->content->cid - new_b->content->cid;
	}
	return new_a->id - new_b->id;
	// work cuz they are int and it is not the case for overflow
}

static void collect_obj(new_obj_t *obj, generic_list_t *copy_news_list)
{
	// going recursively and collect the object
	for (int i = 0; i < obj->content->list_count; ++i) {
		if (obj->content->list[i].is_rect == '0') {
			place_obj_t *place = (place_obj_t *)obj->content->list[i].rp_struct;
			new_obj_t *child = place->new_obj;
			if (!is_duplicate(copy_news_list, child->name)) {
				generic_add_item(copy_news_list, &child);
				collect_obj(child, copy_news_list);
			}
		}
	}
}

static int is_duplicate(generic_list_t *objs, char *name)
{
	// this function check in the copy_news_list to not repeat the same name
	// (duplicate) i call this function when i add a new element.

	for (int i = 0; i < objs->count; ++i) {
		new_obj_t *obj = *(new_obj_t **)get_item_at_index(objs, i);
		if (strcmp(obj->name, name) == 0) {
			return 1;
		}
	}
	return 0;
}

static int is_name_taken(name_list_t *names, char *name)
{
	for (int i = 0; i < names->count; ++i) {
		if (strcmp(names->list[i], name) == 0) {
			return 1;
		}
	}
	return 0;
}
