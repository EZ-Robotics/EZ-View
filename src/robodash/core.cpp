/*
From robodash 2.3.1, https://github.com/unwieldycat/robodash
Modified by EZ-Robotics.

MIT License

Copyright (c) 2025 Thurston A Yates

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include "robodash/apix.h"
#include "EZ-View/screen_queue.hpp"
#include <cstring>
#include <string>

const int view_menu_width = 192;

// ============================== UI Elements ============================== //

lv_obj_t *screen;
lv_obj_t *view_cont;

lv_obj_t *views_open_btn;
lv_obj_t *shade;
lv_obj_t *view_menu;
lv_obj_t *view_list;
lv_obj_t *alert_cont;
lv_obj_t *alert_btn;
lv_obj_t *anim_label;

lv_anim_t anim_sidebar_open;
lv_anim_t anim_sidebar_close;
lv_anim_t anim_shade_hide;
lv_anim_t anim_shade_show;

rd_view_t *current_view;

// ============================ Helper Functions============================ //

bool valid_view(rd_view_t *view) {
	if (view == NULL) return false;

	for (int i = 0; i < lv_obj_get_child_count(view_list); i++) {
		lv_obj_t *child = lv_obj_get_child(view_list, i);
		rd_view_t *reg_view = (rd_view_t *)lv_obj_get_user_data(child);
		if (reg_view == view) return true;
	}

	return false;
}

// ============================== UI Callbacks ============================== //

void view_focus_cb(lv_event_t *event) {
	rd_view_t *view = (rd_view_t *)lv_event_get_user_data(event);
	rd_view_focus(view);
}

void rd_menu_open(void) {
	lv_obj_remove_flag(view_menu, LV_OBJ_FLAG_HIDDEN);
	lv_obj_remove_flag(shade, LV_OBJ_FLAG_HIDDEN);

	if (rd_view_get_anims(current_view) == RD_ANIM_ON) {
		lv_anim_start(&anim_sidebar_open);
		lv_anim_start(&anim_shade_show);
	}
}

void views_btn_cb(lv_event_t *event) { rd_menu_open(); }

void close_cb(lv_event_t *event) {
	if (lv_obj_get_child_count(alert_cont) > 0) {
		lv_obj_remove_flag(alert_btn, LV_OBJ_FLAG_HIDDEN);
	}

	lv_obj_add_flag(alert_cont, LV_OBJ_FLAG_HIDDEN);

	if (rd_view_get_anims(current_view) == RD_ANIM_ON) {
		lv_anim_start(&anim_sidebar_close);
		lv_anim_start(&anim_shade_hide);
	} else {
		lv_obj_add_flag(view_menu, LV_OBJ_FLAG_HIDDEN);
		lv_obj_add_flag(shade, LV_OBJ_FLAG_HIDDEN);
	}
}

void alert_btn_cb(lv_event_t *event) {
	if (!lv_obj_has_flag(alert_cont, LV_OBJ_FLAG_HIDDEN)) return;
	lv_obj_add_flag(alert_btn, LV_OBJ_FLAG_HIDDEN);
	lv_obj_remove_flag(alert_cont, LV_OBJ_FLAG_HIDDEN);
	lv_obj_remove_flag(shade, LV_OBJ_FLAG_HIDDEN);
	if (rd_view_get_anims(current_view) == RD_ANIM_ON) lv_anim_start(&anim_shade_show);
}

void alert_cb(lv_event_t *event) {
	rd_view_t *view = (rd_view_t *)lv_event_get_user_data(event);
	rd_view_focus(view);

	lv_obj_t *alert = lv_event_get_target_obj(event);
	lv_obj_delete(alert);

	if (lv_obj_get_child_count(alert_cont) == 0) {
		lv_obj_add_flag(alert_cont, LV_OBJ_FLAG_HIDDEN);

		if (rd_view_get_anims(current_view) == RD_ANIM_ON) {
			lv_anim_start(&anim_shade_hide);
		} else {
			lv_obj_add_flag(shade, LV_OBJ_FLAG_HIDDEN);
		}
	}
}

// =========================== UI Initialization =========================== //

void create_ui() {
	screen = lv_screen_active();
	lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

	view_cont = lv_obj_create(screen);
	lv_obj_set_size(view_cont, 480, 240);
	lv_obj_add_style(view_cont, &style_bg, 0);
	lv_obj_align(view_cont, LV_ALIGN_TOP_LEFT, 0, 0);

	// ---------------------------- Top Buttons ---------------------------- //

	views_open_btn = lv_button_create(screen);
	lv_obj_set_size(views_open_btn, 32, 32);
	lv_obj_add_style(views_open_btn, &style_core_button, 0);
	lv_obj_add_style(views_open_btn, &style_core_button_pr, LV_STATE_PRESSED);
	lv_obj_align(views_open_btn, LV_ALIGN_TOP_RIGHT, -4, 4);
	lv_obj_add_event_cb(views_open_btn, views_btn_cb, LV_EVENT_PRESSED, NULL);

	lv_obj_t *open_img = lv_image_create(views_open_btn);
	lv_image_set_src(open_img, LV_SYMBOL_COPY);
	lv_obj_set_style_image_recolor(open_img, color_text, 0);
	lv_obj_set_style_image_recolor_opa(open_img, LV_OPA_COVER, 0);
	lv_obj_align(open_img, LV_ALIGN_CENTER, 0, 0);

	alert_btn = lv_button_create(screen);
	lv_obj_set_size(alert_btn, 32, 32);
	lv_obj_add_style(alert_btn, &style_core_button, 0);
	lv_obj_add_style(alert_btn, &style_core_button_pr, LV_STATE_PRESSED);
	lv_obj_align(alert_btn, LV_ALIGN_TOP_RIGHT, -42, 4);
	lv_obj_add_event_cb(alert_btn, alert_btn_cb, LV_EVENT_PRESSED, NULL);
	lv_obj_add_flag(alert_btn, LV_OBJ_FLAG_HIDDEN);

	lv_obj_t *alert_img = lv_image_create(alert_btn);
	lv_image_set_src(alert_img, LV_SYMBOL_BELL);
	lv_obj_set_style_image_recolor(alert_img, color_text, 0);
	lv_obj_set_style_image_recolor_opa(alert_img, LV_OPA_COVER, 0);
	lv_obj_align(alert_img, LV_ALIGN_CENTER, 0, 0);

	// ------------------------------- Shade ------------------------------- //

	shade = lv_obj_create(screen);
	lv_obj_set_size(shade, lv_pct(100), lv_pct(100));
	lv_obj_add_style(shade, &style_core_shade, 0);
	lv_obj_add_flag(shade, LV_OBJ_FLAG_HIDDEN);
	lv_obj_add_event_cb(shade, close_cb, LV_EVENT_PRESSED, NULL);

	// ----------------------------- View Menu ----------------------------- //

	view_menu = lv_obj_create(screen);
	lv_obj_set_size(view_menu, view_menu_width, 240);
	lv_obj_align(view_menu, LV_ALIGN_TOP_RIGHT, 0, 0);
	lv_obj_add_style(view_menu, &style_core_bg, 0);
	lv_obj_add_flag(view_menu, LV_OBJ_FLAG_HIDDEN);

	lv_obj_t *title = lv_label_create(view_menu);
	lv_label_set_text(title, "Select View");
	lv_obj_add_style(title, &style_text_large, 0);
	lv_obj_align(title, LV_ALIGN_TOP_LEFT, 12, 12);

	lv_obj_t *views_close_btn = lv_button_create(view_menu);
	lv_obj_set_size(views_close_btn, 32, 32);
	lv_obj_add_style(views_close_btn, &style_transp, 0);
	lv_obj_add_style(views_close_btn, &style_transp, LV_STATE_PRESSED);
	lv_obj_align(views_close_btn, LV_ALIGN_TOP_RIGHT, -4, 4);
	lv_obj_add_event_cb(views_close_btn, close_cb, LV_EVENT_PRESSED, NULL);

	lv_obj_t *close_img = lv_image_create(views_close_btn);
	lv_image_set_src(close_img, LV_SYMBOL_CLOSE);
	lv_obj_align(close_img, LV_ALIGN_CENTER, 0, 0);

	view_list = lv_list_create(view_menu);
	lv_obj_set_size(view_list, lv_pct(100) - 8, lv_pct(100) - 32);
	lv_obj_add_style(view_list, &style_core_list, 0);
	lv_obj_align(view_list, LV_ALIGN_TOP_LEFT, 4, 36);

	anim_label = lv_label_create(view_menu);
	lv_label_set_text(anim_label, "Animations are disabled\nfor this view");
	lv_obj_add_style(anim_label, &style_text_small, 0);
	lv_obj_add_style(anim_label, &style_text_centered, 0);
	lv_obj_align(anim_label, LV_ALIGN_BOTTOM_MID, 0, -2);
	lv_obj_add_flag(anim_label, LV_OBJ_FLAG_HIDDEN);
	lv_obj_set_style_text_font(anim_label, &lv_font_montserrat_10, 0);

	// -------------------------- Alert Container -------------------------- //

	alert_cont = lv_obj_create(screen);
	lv_obj_set_size(alert_cont, 320, lv_pct(100));
	lv_obj_align(alert_cont, LV_ALIGN_CENTER, 0, 0);
	lv_obj_add_style(alert_cont, &style_transp, 0);
	lv_obj_remove_flag(alert_cont, LV_OBJ_FLAG_CLICKABLE);
	lv_obj_set_flex_align(
	    alert_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START
	);
	lv_obj_set_flex_flow(alert_cont, LV_FLEX_FLOW_COLUMN);
}

void create_anims() {
	// ------------------------- Sidebar Animations ------------------------- //

	lv_anim_init(&anim_sidebar_open);
	lv_anim_set_var(&anim_sidebar_open, view_menu);
	lv_anim_set_duration(&anim_sidebar_open, 200);
	lv_anim_set_exec_cb(&anim_sidebar_open, &anim_x_cb);

	anim_sidebar_close = anim_sidebar_open;

	lv_anim_set_path_cb(&anim_sidebar_open, &lv_anim_path_ease_out);
	lv_anim_set_values(&anim_sidebar_open, view_menu_width, 0);

	lv_anim_set_values(&anim_sidebar_close, 0, view_menu_width);
	lv_anim_set_deleted_cb(&anim_sidebar_close, &anim_del_cb);
	lv_anim_set_path_cb(&anim_sidebar_close, &lv_anim_path_ease_out);

	// -------------------------- Shade Animations -------------------------- //

	lv_anim_init(&anim_shade_hide);
	lv_anim_set_var(&anim_shade_hide, shade);
	lv_anim_set_duration(&anim_shade_hide, 200);
	lv_anim_set_exec_cb(&anim_shade_hide, &anim_opa_cb);

	anim_shade_show = anim_shade_hide;

	lv_anim_set_values(&anim_shade_hide, 144, 0);
	lv_anim_set_deleted_cb(&anim_shade_hide, &anim_del_cb);
	lv_anim_set_values(&anim_shade_show, 0, 144);
}

// =============================== Initialize =============================== //

bool initialized = false;

void initialize() {
	if (initialized) return;

	_init_fs();
	_init_styles();

	create_ui();
	create_anims();
	ez::view::screen_queue_start();

	initialized = true;
}

// =============================== View Class =============================== //

rd_view_t *rd_view_create(const char *name) {
	initialize();

	rd_view_t *view = (rd_view_t *)malloc(sizeof(rd_view_t));

	view->obj = lv_obj_create(lv_screen_active());
	lv_obj_set_size(view->obj, lv_pct(100), lv_pct(100));
	lv_obj_add_flag(view->obj, LV_OBJ_FLAG_HIDDEN);
	lv_obj_add_style(view->obj, &style_bg, 0);
	lv_obj_set_parent(view->obj, view_cont);

	view->_list_btn = lv_list_add_button(view_list, NULL, name);
	lv_obj_add_style(view->_list_btn, &style_core_list_btn, 0);
	lv_obj_add_style(view->_list_btn, &style_list_btn_pr, LV_STATE_PRESSED);
	lv_obj_set_user_data(view->_list_btn, view);
	lv_obj_add_event_cb(view->_list_btn, view_focus_cb, LV_EVENT_PRESSED, view);
	lv_obj_add_event_cb(view->_list_btn, close_cb, LV_EVENT_PRESSED, NULL);

	view->name = strdup(name); // Callers pass strings that don't outlive this
	view->anims = RD_ANIM_ON;
	view->menu_button_hidden = false;

	if (!current_view) rd_view_focus(view);

	return view;
}

void rd_view_del(rd_view_t *view) {
	if (!valid_view(view)) return;

	lv_obj_delete(view->_list_btn);
	lv_obj_delete(view->obj);
	if (current_view == view) current_view = NULL;

	free((void *)view->name);
	free(view);
}

void rd_view_set_anims(rd_view_t *view, rd_anim_state_t state) { view->anims = state; }

rd_anim_state_t rd_view_get_anims(rd_view_t *view) { return view->anims; }

lv_obj_t *rd_view_obj(rd_view_t *view) {
	if (!valid_view(view)) return NULL;

	return view->obj;
}

static void update_menu_button() {
	if (current_view->menu_button_hidden)
		lv_obj_add_flag(views_open_btn, LV_OBJ_FLAG_HIDDEN);
	else
		lv_obj_remove_flag(views_open_btn, LV_OBJ_FLAG_HIDDEN);
}

void rd_view_hide_menu_button(rd_view_t *view) {
	if (!valid_view(view)) return;

	view->menu_button_hidden = true;
	update_menu_button();
}

void rd_view_focus(rd_view_t *view) {
	if (!valid_view(view)) return;

	if (current_view != NULL) lv_obj_add_flag(current_view->obj, LV_OBJ_FLAG_HIDDEN);
	current_view = view;
	lv_obj_remove_flag(current_view->obj, LV_OBJ_FLAG_HIDDEN);
	update_menu_button();

	if (rd_view_get_anims(current_view) == RD_ANIM_ON)
		lv_obj_add_flag(anim_label, LV_OBJ_FLAG_HIDDEN);
	else
		lv_obj_remove_flag(anim_label, LV_OBJ_FLAG_HIDDEN);
}

static void show_alert(rd_view_t *view, const char *msg) {
	if (!valid_view(view)) return;

	if (!lv_obj_has_flag(view_menu, LV_OBJ_FLAG_HIDDEN)) {
		if (rd_view_get_anims(current_view) == RD_ANIM_ON)
			lv_anim_start(&anim_sidebar_close);
		else
			lv_obj_add_flag(view_menu, LV_OBJ_FLAG_HIDDEN);
	}

	if (lv_obj_has_flag(shade, LV_OBJ_FLAG_HIDDEN)) {
		lv_obj_remove_flag(shade, LV_OBJ_FLAG_HIDDEN);
		if (rd_view_get_anims(current_view) == RD_ANIM_ON) lv_anim_start(&anim_shade_show);
	}

	lv_obj_remove_flag(alert_cont, LV_OBJ_FLAG_HIDDEN);

	lv_obj_t *alert = lv_obj_create(alert_cont);
	lv_obj_set_width(alert, lv_pct(100));
	lv_obj_set_height(alert, LV_SIZE_CONTENT);
	lv_obj_add_event_cb(alert, alert_cb, LV_EVENT_CLICKED, view);
	lv_obj_add_style(alert, &style_alert, 0);

	lv_obj_t *origin_label = lv_label_create(alert);
	lv_obj_align(origin_label, LV_ALIGN_TOP_LEFT, 0, 0);
	lv_obj_add_style(origin_label, &style_text_small, 0);
	lv_label_set_text(origin_label, view->name);

	lv_obj_t *alert_msg = lv_label_create(alert);
	lv_obj_align(alert_msg, LV_ALIGN_TOP_LEFT, 0, 18);
	lv_obj_set_width(alert_msg, lv_pct(100));
	lv_obj_add_style(alert_msg, &style_text_medium, 0);
	lv_label_set_long_mode(alert_msg, LV_LABEL_LONG_WRAP);
	lv_label_set_text(alert_msg, msg);
}

void rd_view_alert(rd_view_t *view, const char *msg) {
	ez::view::run_on_screen([view, text = std::string(msg)] { show_alert(view, text.c_str()); });
}
