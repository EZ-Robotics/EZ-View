/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#pragma once

#include <functional>
#include <string>
#include <vector>

#include "EZ-View/screen_queue.hpp"

namespace ez::view {

/// Colors for the dot next to an auton's name
inline constexpr int RED = 0xff4d4d;
inline constexpr int BLUE = 0x4d9dff;
inline constexpr int NO_COLOR = -1;

struct Motor {
  std::string name;
  int port;
};

struct Auton {
  std::string name;
  std::function<void()> action;
  int color = NO_COLOR;
};

/// Adds motors to the Home page. Call this before initialize().
///
/// \param motors
///        the name and port of each motor. A reversed (negative) port works too
///
/// \code
/// void initialize() {
///   ez::view::motors_add({
///       {"Left F", 1},
///       {"Right F", -11},
///       {"Intake", 6},
///   });
///   ez::view::initialize();
/// }
/// \endcode
void motors_add(std::vector<Motor> motors);

/// Adds autons to the Home page. Call this before initialize().
///
/// Only the first line of the name is shown on the Home page. If it doesn't fit, it scrolls.
///
/// \param autons
///        the name of each auton, the function it runs, and the color of its dot if you want one
///
/// \code
/// void red_left() {}
/// void skills() {}
///
/// void initialize() {
///   ez::view::autons_add({
///       {"Red left", red_left, ez::view::RED},
///       {"Skills", skills},
///   });
///   ez::view::initialize();
/// }
/// \endcode
void autons_add(std::vector<Auton> autons);

/// Picks autons with limit switches or bumpers. They do nothing while the robot is enabled at a match, so a bump can't
/// change your auton.
///
/// \param next
///        the three wire port of the button for the next auton, 'A' to 'H'
/// \param previous
///        the three wire port of the button for the previous auton. Leave this out if you only have one button
///
/// \code
/// void initialize() {
///   ez::view::auton_buttons_set('A');
///   ez::view::initialize();
/// }
/// \endcode
void auton_buttons_set(char next, char previous = 0);

/// Changes the color of the hot motors and the auton name.
///
/// \param color
///        a hex color, like 0xff93d5
///
/// \code
/// void initialize() {
///   ez::view::color_set(0x4d9dff);
///   ez::view::initialize();
/// }
/// \endcode
void color_set(int color);

/// Shows the Home page and loads the auton saved on the SD card. Call this after adding your motors and autons. Calling
/// it again does nothing.
///
/// \code
/// void initialize() {
///   ez::view::initialize();
/// }
/// \endcode
void initialize();

/// Runs the selected auton.
///
/// \code
/// void autonomous() {
///   ez::view::auton_run();
/// }
/// \endcode
void auton_run();

}  // namespace ez::view
