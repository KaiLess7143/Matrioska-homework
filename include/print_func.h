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
								const int rects);

void print_info_rect_details(const rect_obj_t *rect, const int K);

void print_info_place_details(const place_obj_t *place, const int K);

// -----------------------------------------------------------------------------

// WORLD

void print_world_success(const char *name, const long *Px, const long *Py);

// -----------------------------------------------------------------------

// Probe

void print_probe_success(const int col, const int tx, const int ty,
						 const generic_list_t *path_output);

void print_no_world(void);
// -----------------------------------------------------------------

void print_invalid_reference(void);

void print_overlap(const char K);

void print_place_success(const char *name, const int id);

#endif