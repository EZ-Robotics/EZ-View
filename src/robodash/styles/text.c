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

// ================================== Text ================================== //

lv_style_t style_text_mono;
lv_style_t style_text_small;
lv_style_t style_text_medium;
lv_style_t style_text_large;
lv_style_t style_text_centered;

void _init_style_text() {
	// Monospaced text
	lv_style_init(&style_text_mono);
	lv_style_set_text_color(&style_text_mono, color_text);
	lv_style_set_text_opa(&style_text_mono, LV_OPA_COVER);
	lv_style_set_text_font(&style_text_mono, &pros_font_dejavu_mono_18);
	lv_style_set_text_letter_space(&style_text_mono, 1);

	// Small text
	lv_style_init(&style_text_small);
	lv_style_set_text_color(&style_text_small, color_text);
	lv_style_set_text_opa(&style_text_small, LV_OPA_COVER);
	lv_style_set_text_font(&style_text_small, &lv_font_montserrat_12);

	// Medium text
	lv_style_init(&style_text_medium);
	lv_style_set_text_color(&style_text_medium, color_text);
	lv_style_set_text_opa(&style_text_medium, LV_OPA_COVER);
	lv_style_set_text_font(&style_text_medium, &lv_font_montserrat_14);

	// Large text
	lv_style_init(&style_text_large);
	lv_style_set_text_color(&style_text_large, color_text);
	lv_style_set_text_opa(&style_text_large, LV_OPA_COVER);
	lv_style_set_text_font(&style_text_large, &lv_font_montserrat_16);

	// Text align
	lv_style_init(&style_text_centered);
	lv_style_set_text_align(&style_text_centered, LV_TEXT_ALIGN_CENTER);
}