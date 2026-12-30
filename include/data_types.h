// Copyright Grigore Victor 315CA

// To not have infinite bucles in when atributing headers (i got some error) i
// decided to have all the typedef structus moved here

#ifndef DATA_TYPES_H
#define DATA_TYPES_H

#include <stddef.h> // for the size_t (suggested by the gcc)

typedef struct {

	void *list; // i want to learn more so i will make it a continues list
	int count;
	int capacity;
	size_t item_size; // so i need the item size to get each element

} generic_list_t;

//  define the element for the list of new's elements
typedef struct {
	long *x, *y, *w, *h, *col;
	int id; // i could use the count to print but i am not sure at this point in
			// hm if it will be the only case so i added
} rect_obj_t;

typedef struct new_obj new_obj_t;

typedef struct obj {
	long *x, *y, *o, *cols, *rows, *px, *py;
	char *component_name;
	new_obj_t *new_obj;
	long *end_x, *end_y;
	int id;
} place_obj_t;

typedef struct {
	void *rp_struct;
	char is_rect; // 1 = rect_obj_t*, 0 = place_obj_t*
} rect_place_list_t;

typedef struct {
	long *start_x, *start_y;
	long *end_x, *end_y;
	int place_id;
} place_fingerprints_t;

// reach the copy milestone and now i need a struct for the content of a new
typedef struct {
	rect_place_list_t *list;
	long *W, *H;
	place_fingerprints_t *place_fingerprints_list;
	int plf_count, plf_capacity; // plf = place_fingerprints
	int cid;
	long rects;
	int list_count, list_capacity, shared;
} new_content_t;

// define object of new
struct new_obj {
	char *name;
	int id;
	new_content_t *content;
};
//  init new obj {NULL, name, W, H, NULL, 0, 0, -1, -1, 0, 0, 0};

typedef struct {
	char **list;
	int count;
	int capacity;
} name_list_t;

typedef struct {

	char *name;		   // the key word
	void **param_list; // a vector o void pointer that will store the params
	short lenght;	   // easier to check the params
} input_data_t;

typedef struct {

	char *name;		// pointer to the name of the root
	long Px, Py;	// the periods
	new_obj_t *obj; // this is the pointer to the root of the new_object, for
					// the probe it will be more easily to acess the rects
					// (hopefully on further task i do not need to change it )
} world_t;

typedef struct {
	// the struct to not aglomerate the function params. Pointer to the
	// structure that are initialized at start and need them until the end
	generic_list_t **lists;
	world_t *WORLD;

} dependencies_t;

typedef struct {
	long i, j, new_x, new_y;
	char is_error; // 1 - error 0 - ok
} probe_cell_color_t;

#endif