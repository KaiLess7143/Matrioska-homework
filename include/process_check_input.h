// Copyright Grigore Victor 315CA

// This function will be called from the main to process the initial string

#ifndef PROCESS_CHECK_IN
#define PROCESS_CHECK_IN

#include "data_types.h"
#include "print_func.h"
#include "milestone_1.h"
#include "print_func.h"

void free_input_data(input_data_t *T);

input_data_t process_string(
	char *BUFF); // return a string that has the key name and all the params

char check_if_params_are_correct(
	input_data_t *
		T); // this will be called by read after the process and check if params
			// are ok return type char to save space '0'-false , '1'-true

#endif
