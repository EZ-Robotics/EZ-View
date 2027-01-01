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

// ================================= Button ================================= //

lv_style_t style_btn;
lv_style_t style_btn_primary;
lv_style_t style_btn_primary_pr;
lv_style_t style_btn_outline;
lv_style_t style_btn_outline_pr;

void _init_style_btn() {
	// Base button
	lv_style_init(&style_btn);
	lv_style_set_radius(&style_btn, 16);
	lv_style_set_image_recolor(&style_btn, color_bg);
	lv_style_set_text_color(&style_btn, color_text);
	lv_style_set_shadow_opa(&style_btn, LV_OPA_TRANSP);

	// Primary button
	lv_style_init(&style_btn_primary);
	lv_style_set_bg_color(&style_btn_primary, color_primary);
	lv_style_set_image_recolor(&style_btn_primary, color_bg);

	// Pressed primary button
	lv_style_init(&style_btn_primary_pr);
	lv_style_set_bg_color(&style_btn_primary_pr, color_primary_dark);

	// Outline button
	lv_style_init(&style_btn_outline);
	lv_style_set_border_color(&style_btn_outline, color_border);
	lv_style_set_border_width(&style_btn_outline, 1);
	lv_style_set_border_opa(&style_btn_outline, LV_OPA_COVER);
	lv_style_set_bg_color(&style_btn_outline, color_bg);
	lv_style_set_image_recolor(&style_btn_outline, color_text);
	lv_style_set_text_color(&style_btn_outline, color_text);

	// Pressed outline button
	lv_style_init(&style_btn_outline_pr);
	lv_style_set_bg_color(&style_btn_outline_pr, color_shade);
}