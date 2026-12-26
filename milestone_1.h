// Copyright Grigore Victor

#ifndef NEW_FUNC
#define NEW_FUNC

#include "generic_list.h"
#include "process_check_input.h"
// NEW function, but i now it is not a function

// define the element for the list of new's elements
typedef struct {
	long *x, *y, *w, *h, *col;
	int id; // i could use the count to print but i am not sure at this point in
			// hm if it will be the only case so i added
} rect_obj_t;

// define object of new
typedef struct {
	rect_obj_t *list;
	char *name;
	long *W, *H;
	int id, cid;
	int rect_count, rect_capacity;

} new_obj_t;

char create_new(
	char *name, long *W, long *H,
	generic_list_t *
		list_of_new_elems); // returns value: '0' - all good, '1' -
							// unknown error, '2' - name taken / invalid command

void free_name_list(void);

void free_news_pointer_list(
	generic_list_t
		*list); // this function needs to free the pointer that store the params
				// in the generic list, the free function in generic list free
				// the the pointer that points to the list o pointer, that point
				// at different structure (so i need to free thoose structure
				// depens on the various params )

char run_new(input_data_t *input_data, generic_list_t *news_list);

char run_rect(input_data_t *input_data, generic_list_t *news_list);

#endif

#ifndef INFO_FUNC
#define INFO_FUNC

#include "generic_list.h"

char run_info(input_data_t *input_data, generic_list_t *news_list);

#endif

#ifndef PROBE_FUNC
#define PROBE_FUNC

#include "process_check_input.h"
#include "world_impl.h"

char run_probe(input_data_t *input_data, world_t *WORLD);

#endif

#ifndef SHOW_FUNC
#define SHOW_FUNC

#include "print_func.h"
#include "world_impl.h"

char run_show(input_data_t *input_data, world_t *WORLD);

#endif