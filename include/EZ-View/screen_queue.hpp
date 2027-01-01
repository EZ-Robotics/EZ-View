/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#pragma once

#include <functional>

namespace ez::view {

/// Changes the screen safely from any task. Put every LVGL call that isn't in a button callback inside of this, or the
/// screen can freeze until the brain restarts.
///
/// The change happens within about 10 ms, after this function returns. If 200 changes are already waiting, this one is
/// skipped.
///
/// \param action
///        the code that changes the screen
void run_on_screen(std::function<void()> action);

/// Starts running the changes given to run_on_screen(). Call this once when you make the first page, before starting any
/// tasks. Calling it again does nothing.
void screen_queue_start();

}  // namespace ez::view
