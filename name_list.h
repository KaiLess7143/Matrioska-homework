// Copyright Grigore Victor 315CA

// A completed operational list to use to check if the name of the functions are
// correct

#ifndef NAME_LIST
#define NAME_LIST

typedef struct {
	char **list;
	int count;
	int capacity;
} name_list_t;

void init_list(name_list_t *list);

int add_name_to_list(name_list_t *list, char *name);

void free_list(name_list_t *list);

int check_if_name_is_unique(name_list_t *list, char *name);

int remove_name_from_the_list(name_list_t *list, char *name);

#endif
