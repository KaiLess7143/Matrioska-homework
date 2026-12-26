// Copyright Grigore Victor 315CA

// All the print function stay in here

#ifndef PRINT_FUNC
#define PRINT_FUNC

// unknown error occured, probably if an allocation has failed, where it will
// specify the function where it happend
void print_unknow_err(const char *where);

void print_name_taken(const char *name);

void print_invalid_argument(void);

void print_invalid_command(void);

void print_new_success(const char *name, const int *id, const int *cid);

void print_rect_name_not_found(const char *name);

void print_rect_out_of_frame(void);

void print_rect_success(const char *name, const int *id);

#endif