// Copyright Grigore Victor 315CA

#include "process_check_input.h"
#include <string.h>
#include <stdlib.h>

// --------------------------HELPER FUNCTIONS---------------------------------

static char new(input_data_t *T);
static char rect(input_data_t *T);
static char info(input_data_t *T);
static char world(input_data_t *T);
static char probe(input_data_t *T);
static char show(input_data_t *T);
static char place(input_data_t *T);
static char render(input_data_t *T);
static char alias_shallow_deep_copy(input_data_t *T);
static char erase(input_data_t *T);
static char drop_save_load(input_data_t *T);
static void change_from_string_to_long_in_param_list(void **p, long value);
static char name_regex(const char *text);
static char number_regex(const char *text);
static long string_to_number(const char *text);

//-----------------------------------------------------------------------------

// this will be called by read after the process and check if params
// are ok return type char to save space '0'-false , '1'-true
char check_if_params_are_correct(input_data_t *T)
{
	// there are a lot of names so i will make a helper for each that check and
	// also transform the char in number if its the case

	if (strcmp(T->name, "NEW") == 0) {
		return new(T);
	} else if (strcmp(T->name, "RECT") == 0) {
		return rect(T);
	} else if (strcmp(T->name, "PLACE") == 0) {
		return place(T);
	} else if (strcmp(T->name, "ERASE") == 0) {
		return erase(T);
	} else if (strcmp(T->name, "INFO") == 0) {
		return info(T);
	} else if (strcmp(T->name, "PROBE") == 0) {
		return probe(T);
	} else if (strcmp(T->name, "ALIAS") == 0) {
		return alias_shallow_deep_copy(T);
	} else if (strcmp(T->name, "SHALLOW") == 0) {
		return alias_shallow_deep_copy(T);
	} else if (strcmp(T->name, "DEEP") == 0) {
		return alias_shallow_deep_copy(T);
	} else if (strcmp(T->name, "DROP") == 0) {
		return drop_save_load(T);
	} else if (strcmp(T->name, "WORLD") == 0) {
		return world(T);
	} else if (strcmp(T->name, "SHOW") == 0) {
		return show(T);
	} else if (strcmp(T->name, "RENDER") == 0) {
		return render(T);
	} else if (strcmp(T->name, "SAVE") == 0) {
		return drop_save_load(T);
	} else if (strcmp(T->name, "LOAD") == 0) {
		return drop_save_load(T);
	} else if (strcmp(T->name, "PEEK") == 0) {
	} else {
		print_unknow_err("check_if_params_are_correct");
		exit(1); // the name check should arleady be done so if we are
				 // here smt went wrong
	}
	return '0';
}

// i will use simple names cuz this function are private only in this .c so no
// need to complicated things
static char new(input_data_t *T)
{
	// the name should be unique but this will be check when we know its sure to
	// go, but i need to be sure the name it between 1 - 255 charachter and
	// contains just (a-zA-Z_.0-9) andd need to check the W,H are numbers and
	// transform them in long, but also the name

	// first check name
	if (name_regex(T->param_list[0]) == '0') {
		return '0';
	}
	if (number_regex(T->param_list[1]) == '0' ||
		number_regex(T->param_list[2]) == '0') {
		return '0';
	}
	// W - param 1 , H - param 2
	long W = string_to_number(T->param_list[1]);
	long H = string_to_number(T->param_list[2]);

	// now free the string which has hold the W,H until now and put the long
	// version

	change_from_string_to_long_in_param_list(&T->param_list[1], W);
	change_from_string_to_long_in_param_list(&T->param_list[2], H);

	return '1';
}

static char rect(input_data_t *T)
{
	// the first param is the name, and the rest needs to be number
	if (name_regex(T->param_list[0]) == '0') {
		return '0';
	}
	for (int i = 1; i < 6; ++i) {
		if (number_regex((char *)T->param_list[i]) == '0') {
			return '0';
		}
	}
	for (int i = 1; i < 6; ++i) {
		long N = string_to_number(T->param_list[i]);
		change_from_string_to_long_in_param_list(&T->param_list[i], N);
	}

	return '1';
}

static char info(input_data_t *T)
{
	// need to check just the name
	if (name_regex(T->param_list[0]) == '0') {
		return '0';
	}
	return '1';
}

static char world(input_data_t *T)
{
	// first param the name, the rest numbers
	if (name_regex(T->param_list[0]) == '0') {
		return '0';
	}
	for (int i = 1; i < 3; ++i) {
		if (number_regex((char *)T->param_list[i]) == '0') {
			return '0';
		}
	}
	for (int i = 1; i < 3; ++i) {
		long N = string_to_number(T->param_list[i]);
		change_from_string_to_long_in_param_list(&T->param_list[i], N);
	}

	return '1';
}

static char probe(input_data_t *T)
{
	// 2 params both numbers
	for (int i = 0; i < 2; ++i) {
		if (number_regex((char *)T->param_list[i]) == '0') {
			return '0';
		}
	}
	for (int i = 0; i < 2; ++i) {
		long N = string_to_number(T->param_list[i]);
		change_from_string_to_long_in_param_list(&T->param_list[i], N);
	}

	return '1';
}

static char show(input_data_t *T)
{
	// 4 pararams all numbers
	for (int i = 0; i < 4; ++i) {
		if (number_regex((char *)T->param_list[i]) == '0') {
			return '0';
		}
	}
	for (int i = 0; i < 4; ++i) {
		long N = string_to_number(T->param_list[i]);
		change_from_string_to_long_in_param_list(&T->param_list[i], N);
	}

	return '1';
}

static char place(input_data_t *T)
{

	// check first for 5 param then need to be sure if the next four all are
	// NULL if not check for number

	// first two are names the rest of all are numbers
	if (name_regex(T->param_list[0]) == '0' ||
		name_regex(T->param_list[1]) == '0') {
		return '0';
	}

	// check if the short form or long ( 0, 1, 2, 3, 4, 5, 6, 7, 8)
	char is_short_from = '0';
	if (T->param_list[5] == NULL && T->param_list[6] == NULL &&
		T->param_list[7] == NULL && T->param_list[8] == NULL) {
		is_short_from = '1';
	}

	if (is_short_from == '1') {
		// put the default values
		// cols rows px py (1, 1, 0, 0)
		long *cols = malloc(sizeof(long));
		long *rows = malloc(sizeof(long));
		long *px = malloc(sizeof(long));
		long *py = malloc(sizeof(long));

		if (!cols || !rows || !px || !py) {
			free(cols);
			free(rows);
			free(px);
			free(py);
			return '0';
		}

		*cols = 1;
		*rows = 1;
		*px = 0;
		*py = 0;

		T->param_list[5] = cols;
		T->param_list[6] = rows;
		T->param_list[7] = px;
		T->param_list[8] = py;
	}

	for (int i = 2; i < ((is_short_from == '0') ? 9 : 5); ++i) {
		if (number_regex((char *)T->param_list[i]) == '0') {
			return '0';
		}
	}
	for (int i = 2; i < ((is_short_from == '0') ? 9 : 5); ++i) {
		long N = string_to_number(T->param_list[i]);
		change_from_string_to_long_in_param_list(&T->param_list[i], N);
	}

	return '1';
}

static char render(input_data_t *T)
{
	// first 5 elements number las string
	// the last one it is a name for a file but it doesn't specify what regex i
	// should make on it (its not specified in the task)

	for (int i = 0; i < 5; ++i) {
		if (number_regex((char *)T->param_list[i]) == '0') {
			return '0';
		}
	}
	for (int i = 0; i < 5; ++i) {
		long N = string_to_number(T->param_list[i]);
		change_from_string_to_long_in_param_list(&T->param_list[i], N);
	}
	// file name idk i asked on forum
	return '1';
}

static char alias_shallow_deep_copy(input_data_t *T)
{
	// both params are names
	if (name_regex(T->param_list[0]) == '0' ||
		name_regex(T->param_list[1]) == '0') {
		return '0';
	}
	return '1';
}

static char erase(input_data_t *T)
{
	// fist name second number
	if (name_regex(T->param_list[0]) == '0') {
		return '0';
	}

	if (number_regex(T->param_list[1]) == '0') {
		return '0';
	}

	long N = string_to_number(T->param_list[1]);
	change_from_string_to_long_in_param_list(&T->param_list[1], N);

	return '1';
}

static char drop_save_load(input_data_t *T)
{
	// just a name
	if (name_regex(T->param_list[0]) == '0') {
		return '0';
	}
	return 1;
}

// idk what name to give
static void change_from_string_to_long_in_param_list(void **p, long value)
{
	// p - is a pointer to the pointer of param list
	// malloc long pointer
	free(*p); // free the old memory
	long *num = malloc(sizeof(long));
	if (!num) {
		exit(1); // we cannot continue
	}
	// so give the pointer num the adress of the value then put the pointer in
	// the p
	*num = value;
	*p = num;
}

static char name_regex(const char *text)
{
	short len = strlen(text);
	if (len < 1 || len > 255) {
		return '0';
	}
	for (short i = 0; i < len; ++i) {
		if (!((text[i] >= 'a' && text[i] <= 'z') ||
			  (text[i] >= 'A' && text[i] <= 'Z') || text[i] == '.' ||
			  text[i] == '_' || (text[i] >= '0' && text[i] <= '9'))) {
			return '0';
		}
	}
	return '1';
}

static char number_regex(const char *text)
{
	short len =
		strlen(text); // If its negative we go to maxim 10^17 maybe the
					  // checker doesnt check number that huge but in
					  // case of an error this will be a posibble cause =))
	if (len < 1 || len > 18) {
		return '0';
	}
	// check first separately in case of being a negative number
	if (text[0] != '-' && (text[0] < '0' || text[0] > '9')) {
		return '0';
	}
	for (short i = 1; i < len; ++i) {
		if (text[i] < '0' || text[i] > '9') {
			return '0';
		}
	}
	return '1';
}

static long string_to_number(const char *text)
{
	// the text should have been check and its confirm that its a number
	char is_negative = '0';
	if (text[0] == '-') {
		is_negative = '1';
	}
	long number = 0;
	for (size_t i = (is_negative == '0') ? 0 : 1; i < strlen(text); ++i) {
		number = number * 10 + (int)(text[i] - '0');
	}
	return (is_negative == '0')
			   ? number
			   : (number * -1); // being cool and i think is faster
}