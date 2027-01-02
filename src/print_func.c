// Copyright Grigore Victor 315CA

#include "print_func.h"
#include "milestone_1.h"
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

void print_name_not_found(const char *name)
{
	printf("Not found: %s\n", name);
}

void print_out_of_frame(void)
{
	printf("Out of frame\n");
}

void print_rect_success(const char *name, const int id)
{
	printf("Added %d to %s\n", id, name);
}

void print_info_new_obj_details(const char *name, const int *id, const int *cid,
								const long *W, const long *H,
								const int *elements, const int shared,
								const long rects) // share its not complete
{
	printf(
		"%s id %d content %d frame %ld %ld elements %d shared %d rects %ld\n",
		name, *id, *cid, *W, *H, *elements, shared, rects);
}

void print_info_rect_details(const rect_obj_t *rect, const int K)
{
	printf("%d RECT %ld %ld %ld %ld %ld\n", K, *rect->x, *rect->y, *rect->w,
		   *rect->h, *rect->col);
}

void print_info_place_details(const place_obj_t *place, const int K)
{

	printf("%d PLACE %s %ld %ld %ld %ld %ld %ld %ld\n", K,
		   place->component_name, *place->x, *place->y, *place->o, *place->cols,
		   *place->rows, *place->px, *place->py);
}

void print_world_success(const char *name, const long *PX, const long *PY)
{
	printf("World %s period %ld %ld\n", name, *PX, *PY);
}

void print_probe_success(const int col, const long tx, const long ty,
						 const generic_list_t *path_output)
{
	// road is not done
	if (col == 0) {
		printf("0\n");
	} else {
		printf("%d tile %ld %ld ", col, tx, ty);
		for (int i = 0; i < path_output->count; ++i) {
			char *s = *(char **)get_item_at_index(path_output, i);
			if (i != (path_output->count - 1)) {
				printf("%s ", s);
			} else {
				printf("%s\n", s);
			}
		}
	}
}

void print_no_world(void)
{
	printf("No world\n");
}

void print_invalid_reference(void)
{
	printf("Invalid reference\n");
}

void print_overlap(const int K)
{
	printf("Overlap with %d\n", K);
}

void print_place_success(const char *name, const int id)
{
	printf("Added %d to %s\n", id, name);
}

void print_invalid_period(void)
{
	printf("Invalid period\n");
}

void print_error_on_file_oppening(char *file)
{
	printf("Cannot open %s\n", file);
}

void print_render_success(char *file, long w, long h)
{
	printf("Rendered %ld x %ld to %s\n", w, h, file);
}

void print_copy_success(char *name, int id, int cid)
{
	printf("Created %s id %d content %d\n", name, id, cid);
}

void print_no_such_element(void)
{
	printf("No such element\n");
}

void print_erase_success(char *name, long k)
{
	printf("Erased %ld from %s\n", k, name);
}

void print_def_in_use(void)
{
	printf("In use\n");
}

void print_drop_success(char *name, int cid, int is_shared)
{
	if (is_shared) {
		printf("Dropped %s, content %d still shared\n", name, cid);
	} else {
		printf("Dropped %s, content %d released\n", name, cid);
	}
}

void print_save_success(int N, int M, char *file)
{
	printf("Saved %d definitions, %d contents to %s\n", N, M, file);
}

void print_invalid_file(void)
{
	printf("Invalid file\n");
}

void print_load_success(int n, int m, char *name)
{
	printf("Loaded %d definitions, %d contents from %s\n", n, m, name);
}

void print_id_not_found(long id)
{
	printf("Not found: %ld\n", id);
}

void print_peek_sucess(char *name, int id, int cid, long W, long H, int n,
					   char **elements)
{
	printf("%s id %d content %d frame %ld %ld elements %d\n", name, id, cid, W,
		   H, n);
	for (int i = 0; i < n; ++i) {
		printf("%s\n", elements[i]);
	}
}