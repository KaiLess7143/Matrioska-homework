// Copyright Grigore Victor 315CA

// This function will be called from the main to process the initial string

#ifndef PROCESS_IN
#define PROCESS_IN

typedef struct {

	char *name;		   // the key word
	void **param_list; // a vector o void pointer that will store the params
	short lenght;	   // easier to check the params
} input_data_t;

void free_input_data(input_data_t *T);

input_data_t process_string(
	char *BUFF); // return a string that has the key name and all the params

#endif

#ifndef CHECK_IN
#define CHECK_IN
				 //  this will check if the params are correct, until now we
				 //  know just that they are the same lenght as expected, now we
				 //  will need to check they are correct by definition

char check_if_params_are_correct(
	input_data_t *
		T); // this will be called by read after the process and check if params
			// are ok return type char to save space '0'-false , '1'-true

#endif