// Copyright Grigore Victor 315CA

// All of this in order to process the input line by line and extract in a list
// the key name and the params, the important function is the process_string(),
// the other functions are private and just helpers, to not complicate more the
// process_input the process_string() will return a struct that contains the key
// and the params that are not check (i will do this in another *.c)

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "process_check_input.h"
#include "print_func.h"

typedef struct {
	short param_len;
	char exit_value;
} input_info_t; // to have more info on the data, i used it to for the
				// check_valid_name() as a return value

static char *get_copy(char *P)
{
	if (!P) {
		return NULL;
	}
	size_t len = strlen(P) + 1; // +1 for the \0
	char *copy = malloc(len);
	if (!copy) {
		return NULL;
	}
	memcpy(copy, P, len);
	return copy;
}

// private function just check if name is in the lsit to not run all the
// strtok in case of error
static input_info_t check_valid_name(char *name)
{
	if (strcmp(name, "EXIT") == 0) {
		return (input_info_t){0, 'q'}; // quit
	}
	if (strcmp(name, "NEW") == 0) {
		return (input_info_t){3, '1'};
	} else if (strcmp(name, "RECT") == 0) {
		return (input_info_t){6, '1'};
	} else if (strcmp(name, "PLACE") == 0) {
		// we return 9 and we will put the default if it is a simple format
		return (input_info_t){9, '1'};
	} else if (strcmp(name, "ERASE") == 0) {
		return (input_info_t){2, '1'};
	} else if (strcmp(name, "INFO") == 0) {
		return (input_info_t){1, '1'};
	} else if (strcmp(name, "PROBE") == 0) {
		return (input_info_t){2, '1'};
	} else if (strcmp(name, "ALIAS") == 0) {
		return (input_info_t){2, '1'};
	} else if (strcmp(name, "SHALLOW") == 0) {
		return (input_info_t){2, '1'};
	} else if (strcmp(name, "DEEP") == 0) {
		return (input_info_t){2, '1'};
	} else if (strcmp(name, "DROP") == 0) {
		return (input_info_t){1, '1'};
	} else if (strcmp(name, "WORLD") == 0) {
		return (input_info_t){3, '1'};
	} else if (strcmp(name, "SHOW") == 0) {
		return (input_info_t){4, '1'};
	} else if (strcmp(name, "RENDER") == 0) {
		return (input_info_t){6, '1'};
	} else if (strcmp(name, "SAVE") == 0) {
		return (input_info_t){1, '1'};
	} else if (strcmp(name, "LOAD") == 0) {
		return (input_info_t){1, '1'};
	} else if (strcmp(name, "PEEK") == 0) {
		return (input_info_t){2, '1'};
	}

	return (input_info_t){0, '0'}; // invalid name
}

// free memory function
void free_input_data(input_data_t *T)
{
	if (!T) {
		return;
	}

	free(T->name);
	for (int i = 0; i < T->lenght; ++i) {
		if (T->param_list[i]) {
			free(T->param_list[i]);
		}
	}
	free(T->param_list);

	T->name = NULL;
	T->param_list = NULL;
	T->lenght = 0;
}

input_data_t process_string(char *BUFF)
{

	const char SEP[] = " \t\n"; // to have the exact lenght on the last
								// i need to also remove the \n which
								// is stored in the string by the fgets()

	// process the string using strtok
	char *p = strtok(BUFF, SEP);

	// check if line is empty
	if (!p) {
		return (input_data_t){NULL, NULL, 0}; // continue
	}

	// check if exception apears
	input_info_t out = check_valid_name(p);
	if (out.exit_value == 'q') {
		return (input_data_t){NULL, NULL, -1}; // tell main to free and exit
	} else if (out.exit_value == '0') {
		print_invalid_command();
		return (input_data_t){NULL, NULL, 0};
	}
	// cuz strtok() return a pointer at the string (in our case at the
	// buffer) if i just create a input_data_t and atribut the params like
	// this input_data_t.param1 = p, when i read the string again it will
	// modified the param, so i need to make a copy to save it

	// now i know the key is good so i can create the data_input_t and make
	// the copies

	input_data_t input_data;
	input_data.name = (char *)get_copy(p);
	// init the list and we know the task lenght from the check so the
	// memory efficienty should be maxium
	input_data.param_list = calloc(out.param_len, sizeof(void *));
	if (!input_data.param_list) {
		// panic i cannot continue
		printf("ERORR: start_reading() smt went wrong the allocation "
			   "failed, stop!!!");
		exit(1); // STOP
	}

	input_data.lenght =
		out.param_len; // give now the expected lenght to be sure it will free
					   // the memory in case of less/more params

	// i need to add a ceheck to not overflow the memory if are more params than
	// intended and be sure i return an error
	short count_param = 0;
	while (p) {
		p = strtok(NULL, SEP);
		if (count_param == out.param_len &&
			p) { // if count param start from 0 when will be equal to default
				 // param_len the pointer should be NULL, if not that means it
				 // has more params, i will print invalid param and simulate
				 // continue
			print_invalid_command();
			// also need to free memory
			free_input_data(&input_data);
			return (input_data_t){NULL, NULL, 0};
		}
		if (p) { // we cannot do get_copy() on NULL
			input_data.param_list[count_param++] = (char *)get_copy(p);
		}
	}
	// check to not have less params
	// exception: PLACE accepts short form (5 params) or long form (9 params)
	if (count_param < out.param_len &&
		!(strcmp(input_data.name, "PLACE") == 0 && count_param == 5)) {
		// again simulate error an prin invalid command
		print_invalid_command();
		// and now we need to free the allocated memory
		free_input_data(&input_data);
		return (input_data_t){NULL, NULL, 0};
	}

	// at this point we should have saved in memory the key word and the
	// possible correct params

	return input_data;
}
