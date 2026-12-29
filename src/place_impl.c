// Copyright Grigore Victor 315CA

#include <string.h>
#include "place_impl.h"

#define L 1000000000
#define LIMIT 1000000000000000000LL

static new_obj_t *find_name_in_news_list(char *name, generic_list_t *news_list);

static char add_fingerprint_to_list(new_obj_t *obj, long *stx, long *sty,
									long *enx, long *eny, int id);

static char add_place_to_list(place_obj_t *place_obj, new_obj_t *obj);

static char is_overlap_f(place_fingerprints_t *plf_list, int plf_count,
						 long *our_start_x, long *our_start_y, long *our_end_x,
						 long *our_end_y);

static void rotate_frame(long *W, long *H, long *o);

char run_place(input_data_t *input_data, generic_list_t *news_list)
{
	// first checking for errors

	long *place_x = (long *)input_data->param_list[2];
	long *place_y = (long *)input_data->param_list[3];
	long *place_o = (long *)input_data->param_list[4];
	long *place_cols = (long *)input_data->param_list[5];
	long *place_rows = (long *)input_data->param_list[6];
	long *place_px = (long *)input_data->param_list[7];
	long *place_py = (long *)input_data->param_list[8];

	new_obj_t *parent_obj =
		find_name_in_news_list((char *)input_data->param_list[0], news_list);

	// 1. check parent name
	if (parent_obj == NULL) {
		print_name_not_found((char *)input_data->param_list[0]);
		free_input_data(input_data);
		return '2';
	}

	new_obj_t *child_obj =
		find_name_in_news_list((char *)input_data->param_list[1], news_list);

	// 2. check child name
	if (child_obj == NULL) {
		print_name_not_found((char *)input_data->param_list[1]);
		free_input_data(input_data);
		return '2';
	}

	// 3. check if o, rows, cols are in problem range
	if (*place_o < 0 || *place_o > 7) {
		print_invalid_argument();
		free_input_data(input_data);
		return '2';
	}
	if (*place_rows < 1 || *place_rows > L) {
		print_invalid_argument();
		free_input_data(input_data);
		return '2';
	}
	if (*place_cols < 1 || *place_cols > L) {
		print_invalid_argument();
		free_input_data(input_data);
		return '2';
	}

	// but here we need to rotate the W H to check if it stays in the range
	long child_W = *child_obj->W;
	long child_H = *child_obj->H;
	rotate_frame(&child_W, &child_H, place_o);

	if (!((*place_cols > 1 && *place_px >= child_W) ||
		  (*place_cols == 1 && *place_px == 0))) {
		print_invalid_argument();
		free_input_data(input_data);
		return '2';
	}

	if (!((*place_rows > 1 && *place_py >= child_H) ||
		  (*place_rows == 1 && *place_py == 0))) {
		print_invalid_argument();
		free_input_data(input_data);
		return '2';
	}

	// 4. invalid reference cid(parent) > cid(child)

	if (parent_obj->cid <= child_obj->cid) {
		print_invalid_reference();
		free_input_data(input_data);
		return '2';
	}

	// 5. print out of frame
	//  the formula is: 𝑊 × 𝐻: 𝑥 ≥ 0, 𝑦 ≥ 0, 𝑥 + (cols − 1) ⋅ 𝑝𝑥 + 𝑤′ ≤ 𝑊 și 𝑦 +
	//  (rows − 1) ⋅ 𝑝𝑦 + ℎ′ ≤ 𝐻 this could exceed the so we cand arrange the
	//  terms and get to this: (cols -1) * px <= W - x - w' <=> cols - 1 <= newW
	//  / px (same for H), we applied this when px , py != 0 si cols si rows !=
	//  1 (when we have the long form )
	if (!(*place_x >= 0 && *place_y >= 0)) {
		print_out_of_frame();
		free_input_data(input_data);
		return '2';
	}

	// same here put the child rotate W and H
	long new_W = *parent_obj->W - child_W - *place_x;
	if (new_W < 0) {
		print_out_of_frame();
		free_input_data(input_data);
		return '2';
	} else if (*place_cols > 1 && !((*place_cols - 1) <= new_W / *place_px)) {
		print_out_of_frame();
		free_input_data(input_data);
		return '2';
	}

	long new_H = *parent_obj->H - child_H - *place_y;
	if (new_H < 0) {
		print_out_of_frame();
		free_input_data(input_data);
		return '2';
	} else if (*place_rows > 1 && !((*place_rows - 1) <= new_H / *place_py)) {
		print_out_of_frame();
		free_input_data(input_data);
		return '2';
	}

	// so this avoid the overflow in case of error (if it is not an error the
	// product do not exceed long format)

	// calculating the coord for the "amprenta"
	// same her for rotation
	long end_x = *place_x + (*place_cols - 1) * *place_px + child_W;
	long end_y = *place_y + (*place_rows - 1) * *place_py + child_H;

	// last check before ok need to check overlap
	// going to check the list of fingerprints in the parent new_object

	char is_overlap =
		is_overlap_f(parent_obj->place_fingerprints_list, parent_obj->plf_count,
					 place_x, place_y, &end_x, &end_y);

	if (is_overlap != '0') {
		print_overlap(is_overlap);
		free_input_data(input_data);
		return '2';
	}

	// all good we need to add the place in the list with the rect calculate the
	// rect form this new place and put the fingerprint into the list

	// alloc space for the end_x and end_y
	long *our_end_x = malloc(sizeof(long));
	if (!our_end_x) {
		free_input_data(input_data);
		return '1';
	}
	*our_end_x = end_x;
	long *our_end_y = malloc(sizeof(long));
	if (!our_end_y) {
		free_input_data(input_data);
		return '1';
	}
	*our_end_y = end_y;

	// alloc the place_struct
	place_obj_t *place_obj = malloc(sizeof(place_obj_t));
	if (!place_obj) {
		free(our_end_x);
		free(our_end_y);
		free_input_data(input_data);
		return '1';
	}

	place_obj->x = place_x;
	place_obj->y = place_y;
	place_obj->o = place_o;
	place_obj->cols = place_cols;
	place_obj->rows = place_rows;
	place_obj->px = place_px;
	place_obj->py = place_py;
	place_obj->component_name = child_obj->name;
	place_obj->end_x = our_end_x;
	place_obj->end_y = our_end_y;
	place_obj->new_obj = child_obj;
	int place_id = get_rect_place_id();
	place_obj->id = place_id;

	// new to ads in the place_rect_list
	char output = add_place_to_list(place_obj, parent_obj);
	if (output == '1') {
		free(place_obj);
		free(our_end_x);
		free(our_end_y);
		free_input_data(input_data);
		return '1';
	}

	// add the fingerprint in the fingerprint list
	char output_1 = add_fingerprint_to_list(parent_obj, place_x, place_y,
											our_end_x, our_end_y, place_id);

	if (output_1 == '1') {
		free(place_obj);
		free(our_end_x);
		free(our_end_y);
		free_input_data(input_data);
		return '1';
	}

	// dynamically calculate the rect
	// formula is cols * rows * rects from the child rects, also need to check
	// to not pass over 10^18
	// cols * rows * rect <= 10^18 so the same aplies for cols  <= 10^18 / rect
	// / rows

	long place_rects = 0;
	if (child_obj->rects) {
		if (*place_cols <= LIMIT / *place_rows / child_obj->rects) {
			place_rects = *place_cols * *place_rows * child_obj->rects;
		}
	}
	if (parent_obj->rects < LIMIT)
		parent_obj->rects += place_rects;
	if (parent_obj->rects >= LIMIT) {
		parent_obj->rects = LIMIT;
	}

	// finaly all done
	free(input_data->param_list[0]);
	free(input_data->param_list[1]);

	print_place_success(parent_obj->name, parent_obj->list_count);

	return '0';
}

static char add_fingerprint_to_list(new_obj_t *obj, long *stx, long *sty,
									long *enx, long *eny, int id)
{
	// to lazy to write start end
	if (obj->plf_count >= obj->plf_capacity) {
		// increase space also by four elements at once
		place_fingerprints_t *temp =
			malloc((obj->plf_capacity + 4) * sizeof(place_fingerprints_t));
		if (!temp) {
			return '1';
		}
		if (obj->place_fingerprints_list) {
			memcpy(temp, obj->place_fingerprints_list,
				   obj->plf_count * sizeof(place_fingerprints_t));
		}
		obj->plf_capacity += 4;
		free(obj->place_fingerprints_list);
		obj->place_fingerprints_list = temp;
	}

	obj->place_fingerprints_list[obj->plf_count].start_x = stx;
	obj->place_fingerprints_list[obj->plf_count].start_y = sty;
	obj->place_fingerprints_list[obj->plf_count].end_x = enx;
	obj->place_fingerprints_list[obj->plf_count].end_y = eny;
	obj->place_fingerprints_list[obj->plf_count].place_id = id;
	obj->plf_count++;

	return '0';
}

static char add_place_to_list(place_obj_t *place_obj, new_obj_t *obj)
{
	if (obj->list_count >= obj->list_capacity) {
		// same increase of the capacity by four elements at once
		rect_place_list_t *temp =
			malloc((obj->list_capacity + 4) * sizeof(rect_place_list_t));
		if (!temp) {
			return '1';
		}
		if (obj->list) {
			memcpy(temp, obj->list,
				   obj->list_count * sizeof(rect_place_list_t));
		}
		free(obj->list);
		obj->list = temp;
		obj->list_capacity += 4;
	}

	obj->list[obj->list_count].rp_struct = place_obj;
	obj->list[obj->list_count].is_rect = '0';
	obj->list_count++;

	return '0';
}

static char is_overlap_f(place_fingerprints_t *plf_list, int plf_count,
						 long *our_start_x, long *our_start_y, long *our_end_x,
						 long *our_end_y)
{
	// if overlap the function need to return K (basically the id) cuz id
	// strat from 1 we can still return zero if not
	for (int i = 0; i < plf_count; ++i) {
		// need to check that the new coord does not overlap with none of
		// the actual ones, this means:  our_start_x / y needs to be bigger
		// than the i_end_x / y , or our_end_x / y needs to be smaller than
		// the the i_start_x / y. Doing this for all of the them should
		// guaranteed no overlap

		// our_x_start is x same for y, the end are already calculated
		long i_end_x = *plf_list[i].end_x;
		long i_end_y = *plf_list[i].end_y;
		long i_start_x = *plf_list[i].start_x;
		long i_start_y = *plf_list[i].start_y;

		if (!((*our_start_x >= i_end_x) || (*our_end_x <= i_start_x) ||
			  (*our_start_y >= i_end_y) || (*our_end_y <= i_start_y))) {
			return plf_list[i].place_id;
		}
	}
	return '0';
}

static new_obj_t *find_name_in_news_list(char *name, generic_list_t *news_list)
{
	// return the obj if it found it or NULL if doesnt exist
	new_obj_t *obj = NULL;
	for (int i = 0; i < news_list->count; ++i) {
		obj = (new_obj_t *)get_item_at_index(news_list, i);
		if (obj) { // fallback in case of obj being null
			if (strcmp(name, obj->name) == 0) {
				return obj;
			}
		}
	}
	return NULL;
}

static void rotate_frame(long *W, long *H, long *o)
{
	if (*o == 0 || *o == 2 || *o == 4 || *o == 6) {
		return; // W,H remain the same
	} else {
		// swap values
		long tmp = *W;
		*W = *H;
		*H = tmp;
	}
}