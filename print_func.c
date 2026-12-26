// Copyright Grigore Victor 315CA

#include "print_func.h"
#include <stdio.h>

void print_unknow_err(const char *where)
{
	printf("\nERROR: An unkown error has occurent in func: %s\n", where);
}

void print_name_taken(const char *name)
{
	printf("Name taken: %s\n", name);
}

void print_invalid_argument(void)
{
	printf("Invalid argument\n");
}

void print_invalid_command(void)
{
	printf("Invalid command\n");
}

void print_new_success(const char *name, const int *id, const int *cid)
{
	printf("Created %s id %d content %d\n", name, *id, *cid);
}

void print_rect_name_not_found(const char *name)
{
	printf("Not found: %s\n", name);
}

void print_rect_out_of_frame(void)
{
	printf("Out of frame\n");
}
void print_rect_success(const char *name, const int *id)
{
	printf("Added %d to %s\n", *id, name);
}