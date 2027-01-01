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

#include "robodash/views/console.hpp"
#include "robodash/apix.h"
#include "EZ-View/screen_queue.hpp"

// Older text is dropped past this, or a long run uses up the memory
static constexpr size_t MAX_TEXT = 2000;

// ============================= Core Functions ============================= //

rd::Console::Console(std::string name) {
	this->view = rd_view_create(name.c_str());

	lv_obj_set_style_bg_color(view->obj, color_bg, 0);

	this->output_cont = lv_obj_create(view->obj);
	lv_obj_set_width(output_cont, lv_pct(100));
	lv_obj_set_height(output_cont, lv_pct(100));
	lv_obj_align(output_cont, LV_ALIGN_CENTER, 0, 0);
	lv_obj_add_style(output_cont, &style_transp, 0);

	this->output = lv_label_create(output_cont);
	lv_obj_set_height(output, LV_SIZE_CONTENT);
	lv_obj_add_style(output, &style_transp, 0);
	lv_obj_add_style(output, &style_text_mono, 0);
	lv_label_set_long_mode(output, LV_LABEL_LONG_WRAP);
}

// =========================== Console Functions =========================== //

void rd::Console::clear() {
	ez::view::run_on_screen([this] {
		lv_label_set_text(this->output, "");
		this->stream.str("");
		this->stream.clear();
	});
}

void rd::Console::print(std::string str) {
	ez::view::run_on_screen([this, str] {
		std::string text = this->stream.str() + str;
		if (text.size() > MAX_TEXT) text.erase(0, text.size() - MAX_TEXT);
		this->stream.str("");
		this->stream << text;
		lv_label_set_text(this->output, text.c_str());
		lv_obj_scroll_to_y(this->output_cont, LV_COORD_MAX, LV_ANIM_OFF);
	});
}

void rd::Console::println(std::string str) { this->print(str + "\n"); }

void rd::Console::focus() {
	ez::view::run_on_screen([this] { rd_view_focus(this->view); });
}
