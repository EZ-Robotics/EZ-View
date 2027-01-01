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

#include "robodash/api.h"
#include "pros/misc.hpp"
#include "robodash/apix.h"
#include "EZ-View/screen_queue.hpp"

// ============================= Core Functions ============================= //

rd::Image::Image(const lv_image_dsc_t *image_dsc, std::string name) {
	this->view = rd_view_create(name.c_str());
	lv_obj_t *image = lv_image_create(view->obj);
	lv_image_set_src(image, image_dsc);
	lv_obj_align(image, LV_ALIGN_CENTER, 0, 0);
	rd_view_set_anims(this->view, RD_ANIM_OFF);
}

rd::Image::Image(lv_image_dsc_t *image_dsc, std::string name)
    : Image(const_cast<const lv_image_dsc_t *>(image_dsc), name) {}

rd::Image::Image(std::string path, std::string name) {
	if (!pros::usd::is_installed()) return;

	this->view = rd_view_create(name.c_str());
	lv_obj_t *image = lv_image_create(view->obj);
	lv_image_set_src(image, ("S:" + path).c_str());
	lv_obj_align(image, LV_ALIGN_CENTER, 0, 0);
	rd_view_set_anims(this->view, RD_ANIM_OFF);
}

void rd::Image::focus() {
	ez::view::run_on_screen([this] { rd_view_focus(this->view); });
}