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
 * @file api.h
 * @brief API entrypoint for robodash
 *
 * Includes all necessary functions to use robodash.
 */

#pragma once

#define ROBODASH
#define RD_VERSION_MAJOR 2
#define RD_VERSION_MINOR 3
#define RD_VERSION_PATCH 1

#include "liblvgl/lvgl.h"

// ========================== Check Compatibility ========================== //

#if LVGL_VERSION_MAJOR != 9
#error "EZ-View needs liblvgl 9"
#endif

#ifndef LV_FONT_MONTSERRAT_12
#error "LVGL install incompatible with robodash, missing font: Montserrat 12"
#endif

#ifndef LV_FONT_MONTSERRAT_14
#error "LVGL install incompatible with robodash, missing font: Montserrat 14"
#endif

#ifndef LV_FONT_MONTSERRAT_16
#error "LVGL install incompatible with robodash, missing font: Montserrat 16"
#endif

// ============================ Include Library ============================ //

#include "core.h"

#ifdef __cplusplus
#include "views/console.hpp"
#include "views/image.hpp"
#include "views/selector.hpp"
#endif