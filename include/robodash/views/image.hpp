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
 * @file image.hpp
 * @brief Robodash Image
 * @ingroup image
 */

#pragma once
#include "robodash/api.h"
#include <string>

namespace rd {

/**
 * @defgroup image Image
 * @brief An image display
 * @note All images must be converted using LVGL's online image converter
 * tool. (https://lvgl.io/tools/imageconverter)
 * @warning Images should be converted into an indexed color format for
 * performance. CF_INDEXED_4_BIT or CF_INDEXED_8_BIT is reccomended for
 * color images.
 *
 * @image html image.png
 *
 * Displays still images from an SD card or C array.
 */

/**
 * @brief Image class
 * @ingroup image
 */
class Image {
	/// @addtogroup image
	/// @{

	/// @name Image Functions
  private:
	rd_view_t *view;

  public:
	/**
	 * @brief Create a new Image
	 *
	 * @param path File path to the binary-formatted image on SD card
	 * @param name Name to display on screen
	 */
	Image(std::string path, std::string name = "Image");

	/**
	 * @brief Create a new Image
	 *
	 * @param image_dsc Pointer to LVGL image descriptor object
	 * @param name Name to display on screen
	 */
	Image(lv_image_dsc_t *image_dsc, std::string name = "Image");

	/**
	 * @brief Create a new Image
	 *
	 * @param image_dsc Pointer to constant LVGL image descriptor object
	 * @param name Name to display on screen
	 */
	Image(const lv_image_dsc_t *image_dsc, std::string name = "Image");

	/**
	 * @brief Set this view to the active view
	 */
	void focus();

	/// @}
};

} // namespace rd
