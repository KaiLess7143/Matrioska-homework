// Copyright Grigore Victor 315CA

#include "place_impl.h"
#include <string.h>

static void copy_rect_place_list(new_content_t *scr_content,
								 new_content_t *copy_content);

char run_shallow(input_data_t *input_data, generic_list_t *news_list)
{
	// check error reuse the alias
	new_obj_t *src_obj =
		alias_shallow_deep_check_for_error(news_list, input_data);

	if (!src_obj) {
		return '2'; // in function is also freeing the input
	}

	// add the name to the names list (same code as in alias)
	name_list_t *name_list = init_name_list();
	if (add_name_to_list(name_list, (char *)input_data->param_list[1]) != 0) {
		// fallback in case of error
		print_unknow_err("run_shallow");
		free_input_data(input_data);
		return '1';
	}
	int id = get_new_id(0);

	// now make a copy of the content
	new_content_t *content = malloc(sizeof(new_content_t));
	content->cid = id;
	copy_new_content(src_obj->content, content);

	new_obj_t *copy_obj = malloc(sizeof(new_obj_t));
	if (!copy_obj) {
		remove_name_from_the_list(name_list, (char *)input_data->param_list[1]);
		print_unknow_err("run_shallow");
		free_input_data(input_data);
		free(content->list);
		free(content->place_fingerprints_list);
		free(content->W);
		free(content->H);
		free(content);
		return '1';
	}
	copy_obj->name = input_data->param_list[1];
	copy_obj->id = id;
	copy_obj->content = content;

	if (generic_add_item(news_list, &copy_obj)) {
		// fallback in case of error
		free(copy_obj);
		remove_name_from_the_list(name_list, (char *)input_data->param_list[1]);
		print_unknow_err("run_shallow");
		free_input_data(input_data);
		free(content->list);
		free(content->place_fingerprints_list);
		free(content->W);
		free(content->H);
		free(content);
		return '1';
	}

	print_copy_success(input_data->param_list[1], id, id);
	free(input_data->param_list[0]);
	return '0';
}

void copy_new_content(new_content_t *scr_content, new_content_t *copy_content)
{
	// copy the rect_place_list (deep copy pentru fiecare element)
	copy_rect_place_list(scr_content, copy_content);

	// copy W , H
	long *cp_w = malloc(sizeof(long));
	long *cp_h = malloc(sizeof(long));
	*cp_w = *scr_content->W;
	*cp_h = *scr_content->H;
	copy_content->W = cp_w;
	copy_content->H = cp_h;

	// copy fingerprints_list
	place_fingerprints_t *fingers = NULL;
	if (scr_content->plf_capacity > 0) {
		fingers =
			malloc(sizeof(place_fingerprints_t) * scr_content->plf_capacity);
		if (scr_content->plf_count > 0) {
			memcpy(fingers, scr_content->place_fingerprints_list,
				   sizeof(place_fingerprints_t) * scr_content->plf_count);
		}
	}

	copy_content->place_fingerprints_list = fingers;
	copy_content->plf_capacity = scr_content->plf_capacity;
	copy_content->plf_count = scr_content->plf_count;

	copy_content->rects = scr_content->rects;
	copy_content->shared = 1;
}

static void copy_rect_place_list(new_content_t *scr_content,
								 new_content_t *copy_content)
{
	rect_place_list_t *dest = NULL;
	if (scr_content->list_capacity > 0) {
		dest = malloc(sizeof(rect_place_list_t) * scr_content->list_capacity);
		for (int i = 0; i < scr_content->list_count; ++i) {
			dest[i].is_rect = scr_content->list[i].is_rect;
			if (dest[i].is_rect == '1') {
				rect_obj_t *sr = (rect_obj_t *)scr_content->list[i].rp_struct;
				rect_obj_t *dr = malloc(sizeof(rect_obj_t));
				dr->x = malloc(sizeof(long));
				*dr->x = *sr->x;
				dr->y = malloc(sizeof(long));
				*dr->y = *sr->y;
				dr->w = malloc(sizeof(long));
				*dr->w = *sr->w;
				dr->h = malloc(sizeof(long));
				*dr->h = *sr->h;
				dr->col = malloc(sizeof(long));
				*dr->col = *sr->col;
				dest[i].rp_struct = dr;
			} else {
				place_obj_t *sp = (place_obj_t *)scr_content->list[i].rp_struct;
				place_obj_t *dp = malloc(sizeof(place_obj_t));
				dp->new_obj = sp->new_obj; // same definiton in shallow
				dp->component_name = sp->component_name;
				dp->id = sp->id;
				dp->x = malloc(sizeof(long));
				*dp->x = *sp->x;
				dp->y = malloc(sizeof(long));
				*dp->y = *sp->y;
				dp->o = malloc(sizeof(long));
				*dp->o = *sp->o;
				dp->cols = malloc(sizeof(long));
				*dp->cols = *sp->cols;
				dp->rows = malloc(sizeof(long));
				*dp->rows = *sp->rows;
				dp->px = malloc(sizeof(long));
				*dp->px = *sp->px;
				dp->py = malloc(sizeof(long));
				*dp->py = *sp->py;
				dp->end_x = malloc(sizeof(long));
				*dp->end_x = *sp->end_x;
				dp->end_y = malloc(sizeof(long));
				*dp->end_y = *sp->end_y;
				dest[i].rp_struct = dp;
			}
		}
	}

	copy_content->list = dest;
	copy_content->list_count = scr_content->list_count;
	copy_content->list_capacity = scr_content->list_capacity;
}
