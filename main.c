// Copyright Grigore Victor

#include <stdio.h>
#include "process_check_input.h"
#include "print_func.h"
#include "milestone_1.h"
#include "generic_list.h"
#include "routing.h"
void start_reading()
{
	char BUFF[1030];
	generic_list_t **lists = init_all_generic_list();
	while (fgets(BUFF, sizeof(BUFF), stdin) != NULL) {
		input_data_t input_data = process_string(BUFF); // process string

		if (input_data.lenght == -1) { // the call for EXIT
			free_input_data(&input_data);
			break;
		}

		if (input_data.param_list == NULL) { // if error continue
			free_input_data(&input_data);
			continue;
		}
		if (check_if_params_are_correct(&input_data) == '0') {
			print_invalid_command();
			free_input_data(&input_data);
			continue;
		}

		char output = route_and_run_command_by_name(&input_data, lists);

		if (output == '2') {
			continue;
		}
	}
	FREE_ALL(lists);
}

int main(void)
{

	// strat reading (the idea read the whole line then check the command
	// the params, strtok to cut it by spaces, be doing this it will be more
	// easier to check is the function has invalid params)
	start_reading();
}