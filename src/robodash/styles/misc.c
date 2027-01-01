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

// ============================= Miscellaneous ============================= //

lv_style_t style_bg;
lv_style_t style_transp;
lv_style_t style_alert;

void _init_style_misc() {
	// Background
	lv_style_init(&style_bg);
	lv_style_set_border_width(&style_bg, 0);
	lv_style_set_radius(&style_bg, 0);
	lv_style_set_bg_color(&style_bg, lv_color_black());
	lv_style_set_text_color(&style_bg, color_text);
	lv_style_set_pad_all(&style_bg, 0);

	// Transparent
	lv_style_init(&style_transp);
	lv_style_set_bg_opa(&style_transp, LV_OPA_TRANSP);
	lv_style_set_border_opa(&style_transp, LV_OPA_TRANSP);
	lv_style_set_radius(&style_transp, 0);
	lv_style_set_pad_all(&style_transp, 0);
	lv_style_set_shadow_width(&style_transp, 0);

	// Alert style
	lv_style_init(&style_alert);
	lv_style_set_radius(&style_alert, 4);
	lv_style_set_bg_color(&style_alert, color_red);
	lv_style_set_border_width(&style_alert, 0);
	lv_style_set_pad_all(&style_alert, 8);
	lv_style_set_image_recolor(&style_alert, color_bg);
	lv_style_set_text_color(&style_alert, color_text);
	lv_style_set_shadow_opa(&style_alert, LV_OPA_TRANSP);
}