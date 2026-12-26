// Copyright Grigore Victor 315CA

#include "name_list.h"
#include "milestone_1.h"
#include "print_func.h"
#include "generic_list.h"
#include "process_check_input.h"
#include <stdlib.h>
#include <string.h>

//---------------Helper functions------------

static int get_new_id(void);
static void *init_name_list();
static new_obj_t init_new(char *name, long *W, long *H, name_list_t *name_list);
static void free_new_obj(new_obj_t *obj);

//--------------------------------------------

// this function is the public that will add and create the new_func in the list
// return values are: '0' - all good, '1' -  unkown error , '2' - name taken
// error / invalid argument (the functions print the error)
char create_new(char *name, long *W, long *H, generic_list_t *list_of_new_elems)
{
	new_obj_t new_obj = init_new(name, W, H, init_name_list());
	if (new_obj.id == -1) { // if it has been an error
		return '1';
	}
	if (new_obj.id == -2) { // name-taken or invalid argument
		return '2';
	}

	if (generic_add_item(list_of_new_elems, &new_obj)) {
		print_unknow_err("create_new");
		return '1';
	}
	print_new_success(name, &new_obj.id, &new_obj.cid);
	return '0';
}

void free_name_list(
	void) // this frees the names vector to check if names do
		  // not repeat (calling this function at the end of program)
{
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
		new_obj_t *obj = (new_obj_t *)get_item_at_index(list, i);
		// so the obj is the pointer to the new_obj whic has
		// some pointer init that are allocated dynamic
		free_new_obj(obj);
	}
}

// private function to get unique id
static int get_new_id(void)
{
	static int new_id = 0;
	new_id++;
	return new_id;
}

// init the name_list, return the pointer to it to also free it when i need
static void *init_name_list()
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
		return (new_obj_t){NULL, NULL, NULL, NULL, -1, -1, 0, 0};
	} else if (output == 2) {
		// name taken error code
		print_name_taken(name);
		return (new_obj_t){NULL, NULL, NULL, NULL, -2, -2, 0, 0};
	} else {
		// check if W,H are on board
		if (*W < 1 || *H < 1) {
			// invalid argument
			print_invalid_argument();
			remove_name_from_the_list(name_list, name);
			return (new_obj_t){NULL, NULL, NULL, NULL, -2, -2, 0, 0};
		}
		// get id
		int id = get_new_id();

		// until this point i have the id, the name check and added, the W,H
		// check, the list will have null and cid the same as id

		return (new_obj_t){NULL, name, W, H, id, id, 0, 0};
	}
}

static void free_new_obj(new_obj_t *obj)
{ // frees the pointer init the struct whic are allocated dynamic
	if (!obj) {
		return; // fallback
	}
	free(obj->W);
	free(obj->H);
	// free the rect list
	for (int i = 0; i < obj->rect_count; ++i) {
		free(obj->list[i].x);
		free(obj->list[i].y);
		free(obj->list[i].w);
		free(obj->list[i].h);
		free(obj->list[i].col);
	}
	free(obj->list);
	// name is will be freed by the free_name_list()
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

static int get_rect_id(void)
{
	static int rect_id = 0;
	rect_id++;
	return rect_id;
}

static char add_rect_to_new_obj(void **param_list, new_obj_t *obj)
{
	if (obj->rect_count < obj->rect_capacity) {
		int idx = obj->rect_count;

		obj->list[idx].x = (long *)param_list[1];
		obj->list[idx].y = (long *)param_list[2];
		obj->list[idx].w = (long *)param_list[3];
		obj->list[idx].h = (long *)param_list[4];
		obj->list[idx].col = (long *)param_list[5];
		obj->list[idx].id = get_rect_id();
		obj->rect_count++;
	} else {
		// same for malloc from new_name
		rect_obj_t *temp =
			malloc((obj->rect_capacity + 4) * sizeof(rect_obj_t));
		if (!temp) {
			return '1';
		}

		obj->rect_capacity += 4; // temp has worked so we increase the capacity

		if (obj->list) { // the list need to have sth init
			memcpy(temp, obj->list, sizeof(rect_obj_t) * obj->rect_count);
		}
		int idx = obj->rect_count;
		temp[idx].x = (long *)param_list[1];
		temp[idx].y = (long *)param_list[2];
		temp[idx].w = (long *)param_list[3];
		temp[idx].h = (long *)param_list[4];
		temp[idx].col = (long *)param_list[5];
		temp[idx].id = get_rect_id();

		free(obj->list);
		obj->list = temp;

		obj->rect_count++;
	}
	return '0';
}

char run_rect(input_data_t *input_data, generic_list_t *news_list)
{
	// check if the rect name match one of the news list names
	char *name = input_data->param_list[0];
	int id = -1; // unitialized
	new_obj_t *obj = NULL;
	for (int i = 0; i < news_list->count; ++i) {
		obj = (new_obj_t *)get_item_at_index(news_list, i);
		if (strcmp(name, obj->name) == 0) {
			id = i; // find the match and break
			break;
		}
	}
	// name not found
	if (id == -1) {
		print_rect_name_not_found(name);
		free_input_data(input_data);
		return '2'; // just continue
	}

	// invalid argument (w < 1 , h < 1 , col not include in {1 .. 255})
	if (*(long *)input_data->param_list[3] < 1 ||
		*(long *)input_data->param_list[4] < 1 ||
		*(long *)input_data->param_list[5] < 1 ||
		*(long *)input_data->param_list[5] > 255) {
		free_input_data(input_data);
		print_invalid_argument();
		return '2';
	}

	// out of frame
	if ((*(long *)input_data->param_list[1] +
		 *(long *)input_data->param_list[3]) > *obj->W ||
		(*(long *)input_data->param_list[2] +
		 *(long *)input_data->param_list[4]) > *obj->H ||
		*(long *)input_data->param_list[1] < 0 ||
		*(long *)input_data->param_list[2] < 0) {
		print_rect_out_of_frame();
		free_input_data(input_data);
		return '2';
	}

	// in case of some error abort and free memory
	if (add_rect_to_new_obj(input_data->param_list, obj) == '1') {
		free_input_data(input_data);
		return '1';
	}

	print_rect_success(input_data->param_list[0],
					   &obj->list[obj->rect_count - 1].id);

	free(input_data->param_list[0]); // free the name of the new_obj, we do not
									 // need to store it
	return '0';
}