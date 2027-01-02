// Copyright Grigore Victor 315CA

#include "milestone_1.h"
#include <stdlib.h>
#include <string.h>

//---------------Helper functions------------

int get_new_id(int is_load);
void *init_name_list();
static new_obj_t init_new(char *name, long *W, long *H, name_list_t *name_list);
void free_new_obj(new_obj_t *obj);

//--------------------------------------------

// this function is the public that will add and create the new_func in the list
// return values are: '0' - all good, '1' -  unkown error , '2' - name taken
// error / invalid argument (the functions print the error)
char create_new(char *name, long *W, long *H, generic_list_t *list_of_new_elems)
{
	new_obj_t tmp = init_new(name, W, H, init_name_list());
	if (tmp.id == -1) { // if it has been an error
		return '1';
	}
	if (tmp.id == -2) { // name-taken or invalid argument
		return '2';
	}

	new_obj_t *new_obj = malloc(sizeof(new_obj_t));
	if (!new_obj) {
		free_new_obj(&tmp);
		print_unknow_err("create_new");
		return '1';
	}
	*new_obj = tmp;

	if (generic_add_item(list_of_new_elems, &new_obj)) {
		free_new_obj(new_obj);
		free(new_obj);
		print_unknow_err("create_new");
		return '1';
	}
	print_new_success(name, &new_obj->id, &new_obj->content->cid);
	return '0';
}

void free_name_list(void)
{
	// this frees the names vector to check if names do
	// not repeat (calling this function at the end of program)
	name_list_t *T = init_name_list();
	free_list(T);
}

void free_news_pointer_list(
	generic_list_t
		*list) // this function needs to free the pointer that store the params
			   // in the generic list, the free function in generic list free
			   // the the pointer that points to the list o pointer, that point
			   // at different structure (so i need to free thoose structure
			   // depens on the various params )
{
	for (int i = 0; i < list->count; ++i) {
		new_obj_t *obj = *(new_obj_t **)get_item_at_index(list, i);
		// so the obj is the pointer to the new_obj whic has
		// some pointer init that are allocated dynamic
		free_new_obj(obj);
		free(obj);
	}
}

char run_new(input_data_t *input_data, generic_list_t *news_list)
{
	char out = create_new((char *)input_data->param_list[0],
						  (long *)input_data->param_list[1],
						  (long *)input_data->param_list[2], news_list);

	if (out == '1') {
		print_unknow_err("create_new");
		free_input_data(input_data);
		exit(1);
	} else if (out == '2') {
		// we need to continue but be sure the memory is freed
		free_input_data(input_data); // the create_new it will transfer the
									 // ownership if it works
		return '2';
	}

	// test print for NEW
	// printf("[New]: Name - %s , W - %ld, H - %ld\n",
	// 	   (char *)input_data.param_list[0],
	// 	   *(long *)input_data.param_list[1],
	// 	   *(long *)input_data.param_list[2]);

	return '0';
}

// private function to get unique id
int get_new_id(int init)
{
	static int id = 0;
	if (init == -2) {
		return id + 1; // for save to get exactly the id
	}
	if (init < 0) {
		id = 0;
		return id;
	}
	if (init != 0) {
		id = init;
		return id;
	}
	return ++id;
}

// init the name_list, return the pointer to it to also free it when i need
void *init_name_list()
{
	static int initialized = 0;
	static name_list_t name_list;
	if (!initialized) {
		init_list(&name_list);
		initialized = 1;
	}
	return &name_list;
}

// private function, just init the new
static new_obj_t init_new(char *name, long *W, long *H, name_list_t *name_list)
{

	int output = add_name_to_list(name_list, name);
	if (output == 1) {
		// probably just allocation error
		print_unknow_err("init_new");
		return (new_obj_t){NULL, -1, NULL};
	} else if (output == 2) {
		// name taken error code
		print_name_taken(name);
		return (new_obj_t){NULL, -2, NULL};
	} else {
		// check if W,H are on board
		if (*W < 1 || *H < 1) {
			// invalid argument
			print_invalid_argument();
			remove_name_from_the_list(name_list, name);
			return (new_obj_t){NULL, -2, NULL};
		}
		// now alloc the content
		new_content_t *content = malloc(sizeof(new_content_t));
		if (!content) {
			print_unknow_err("init_new");
			remove_name_from_the_list(name_list, name);
			return (new_obj_t){NULL, -1, NULL};
		}

		// get id
		int id = get_new_id(0);

		content->list = NULL;
		content->W = W;
		content->H = H;
		content->place_fingerprints_list = NULL;
		content->plf_count = 0;
		content->plf_capacity = 0;
		content->cid = id;
		content->rects = 0;
		content->list_count = 0;
		content->list_capacity = 0;
		content->shared =
			1; // start from 1 and also this is the shared from info

		return (new_obj_t){name, id, content};
	}
}

void free_new_obj(new_obj_t *obj)
{ // frees the pointer init the struct whic are allocated dynamic
	if (!obj || !obj->content) {
		return; // fallback
	}
	new_content_t *content = obj->content;
	content->shared--; // remove the elem from reference and free all if its
					   // zero
	// free the rect list (old comment =))
	if (content->shared == 0) {
		free(content->W);
		free(content->H);
		for (int i = 0; i < content->list_count; ++i) {
			if (content->list[i].is_rect == '1') {
				rect_obj_t *rect = (rect_obj_t *)content->list[i].rp_struct;
				free(rect->x);
				free(rect->y);
				free(rect->w);
				free(rect->h);
				free(rect->col);
				free(rect);
			} else {
				place_obj_t *place = (place_obj_t *)content->list[i].rp_struct;
				free(place->x);
				free(place->y);
				free(place->o);
				free(place->cols);
				free(place->rows);
				free(place->px);
				free(place->py);
				free(place->end_x);
				free(place->end_y);
				free(place);
			}
		}
		free(content->list);
		free(content->place_fingerprints_list);
		free(content);
	}
	obj->content = NULL;
	// name is will be freed by the free_name_list()
}
