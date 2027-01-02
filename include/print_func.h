// Copyright Grigore Victor 315CA

// All the print function stay in here

#ifndef PRINT_FUNC
#define PRINT_FUNC

#include "data_types.h"
// unknown error occured, probably if an allocation has failed, where it will
// specify the function where it happend
void print_unknow_err(const char *where);

void print_name_taken(const char *name);

void print_invalid_argument(void);

void print_invalid_command(void);

void print_new_success(const char *name, const int *id, const int *cid);

void print_name_not_found(const char *name);

void print_out_of_frame(void);

void print_rect_success(const char *name, const int id);

// INFO
void print_info_new_obj_details(const char *name, const int *id, const int *cid,
								const long *W, const long *H,
								const int *elements, const int shared,
								const long rects);

void print_info_rect_details(const rect_obj_t *rect, const int K);

void print_info_place_details(const place_obj_t *place, const int K);

// -----------------------------------------------------------------------------

// WORLD

void print_world_success(const char *name, const long *Px, const long *Py);

// -----------------------------------------------------------------------

// Probe

void print_probe_success(const int col, const long tx, const long ty,
						 const generic_list_t *path_output);

void print_no_world(void);
// -----------------------------------------------------------------

void print_invalid_reference(void);

void print_overlap(const int K);

void print_place_success(const char *name, const int id);

void print_invalid_period(void);

void print_error_on_file_oppening(char *file);

void print_render_success(char *file, long w, long h);

void print_copy_success(char *name, int id, int cid);

void print_no_such_element(void);

void print_erase_success(char *name, long k);

void print_def_in_use(void);

void print_drop_success(char *name, int cid, int is_shared);

void print_save_success(int N, int M, char *file);

void print_invalid_file(void);

void print_load_success(int n, int m, char *name);

void print_id_not_found(long id);

void print_peek_sucess(char *name, int id, int cid, long W, long H, int n,
					   char **elements);

#endif