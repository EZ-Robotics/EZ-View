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

#include "liblvgl/misc/lv_color.h"
#include "robodash/apix.h"

// ================================= Colors ================================= //

int hue = 200;

lv_color_t color_bg;
lv_color_t color_border;
lv_color_t color_shade;
lv_color_t color_primary;
lv_color_t color_primary_dark;
lv_color_t color_text;
lv_color_t color_red;

lv_color_t color_bar;
lv_color_t color_bar_dark;
lv_color_t color_bar_outline;

void _init_colors() {
	color_bg = lv_color_hsv_to_rgb(hue, 50, 10);
	color_border = lv_color_hsv_to_rgb(hue, 25, 50);
	color_shade = lv_color_hsv_to_rgb(hue, 50, 25);
	color_primary = lv_color_hsv_to_rgb(hue, 75, 100);
	color_primary_dark = lv_color_hsv_to_rgb(hue, 75, 50);
	color_text = lv_color_hsv_to_rgb(hue, 10, 100);
	color_bar = lv_color_hsv_to_rgb(hue, 50, 25);
	color_bar_dark = lv_color_hsv_to_rgb(hue, 50, 15);
	color_bar_outline = lv_color_hsv_to_rgb(hue, 10, 50);
	color_red = lv_color_hsv_to_rgb(0, 75, 100);
}
