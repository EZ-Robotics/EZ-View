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

/**
 * @file core.h
 * @brief Robodash core header
 * @ingroup core
 */

#pragma once

#include "liblvgl/lvgl.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup core Core
 * @brief The view management system.
 *
 * The LVGL view management system to enable compatibility between templates that provide LVGL GUIs.
 * Knowledge of LVGL is required to use this API.
 */

/// @addtogroup core
/// @{

/**
 * @brief Animation state
 */
typedef enum rd_anim_state { RD_ANIM_ON, RD_ANIM_OFF } rd_anim_state_t;

/**
 * @brief Robodash view structure
 */
typedef struct rd_view {
	const char *name;
	lv_obj_t *obj;
	lv_obj_t *_list_btn;
	rd_anim_state_t anims;
	bool menu_button_hidden;
} rd_view_t;

/**
 * @brief Create a view
 *
 * @param name Name of the view
 * @return A pointer to a view object
 */
rd_view_t *rd_view_create(const char *name);

/**
 * @brief Set a view to the currently active view
 *
 * @param view View to focus
 */
void rd_view_focus(rd_view_t *view);

/**
 * @brief Delete a view
 * @warning Deleting a view will free the memory the view occupied, but will not set any variables
 * pointing to said view `NULL`.
 *
 * @param view View to delete
 */
void rd_view_del(rd_view_t *view);

/**
 * @brief Get the view's lvgl object
 *
 * @param view View to query
 */
lv_obj_t *rd_view_obj(rd_view_t *view);

/**
 * @brief Push an alert
 *
 * Pushes an alert to the screen, regardless of which view is active.
 *
 * @param view View to link back to
 * @param msg Message to display
 */
void rd_view_alert(rd_view_t *view, const char *msg);

/**
 * @brief Enable or disable animations for a view
 *
 * @param view View to modify
 * @param state Animation state
 */
void rd_view_set_anims(rd_view_t *view, rd_anim_state_t state);

/**
 * @brief Get the animation state for a view
 *
 * @param view View to query
 * @return The animation state
 */
rd_anim_state_t rd_view_get_anims(rd_view_t *view);

/**
 * @brief Hide the menu button while this view is open
 *
 * The view has to call rd_menu_open() itself, or there's no way to leave it.
 *
 * @param view View to modify
 */
void rd_view_hide_menu_button(rd_view_t *view);

/**
 * @brief Open the menu that switches views
 */
void rd_menu_open(void);

/// @}

#ifdef __cplusplus
}
#endif