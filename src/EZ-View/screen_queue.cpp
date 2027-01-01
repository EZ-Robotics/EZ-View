/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#include "EZ-View/screen_queue.hpp"

#include <atomic>
#include <utility>

#include "liblvgl/lvgl.h"

namespace ez::view {
namespace {

// PROS draws the screen from its own task with no lock, and LVGL 9 loops forever if another task changes anything while
// a frame is being drawn. So other tasks only add to this list, and the screen task makes the changes between frames.
//
// The list uses atomics instead of a lock because PROS deletes tasks when the match mode changes. A task deleted while
// holding a lock would leave it locked, and the screen would never update again.
struct WaitingAction {
  std::function<void()> action;
  WaitingAction* next;
};

constexpr int MAX_WAITING = 200;

std::atomic<WaitingAction*> newest_waiting{nullptr};
std::atomic<int> waiting_count{0};
bool started = false;

// The list is newest first, and actions have to run oldest first
WaitingAction* reverse(WaitingAction* newest) {
  WaitingAction* oldest = nullptr;
  while (newest != nullptr) {
    WaitingAction* next = newest->next;
    newest->next = oldest;
    oldest = newest;
    newest = next;
  }
  return oldest;
}

// Runs on the screen task, between frames
void run_waiting(lv_timer_t*) {
  WaitingAction* current = reverse(newest_waiting.exchange(nullptr));
  while (current != nullptr) {
    waiting_count--;
    current->action();
    WaitingAction* finished = current;
    current = current->next;
    delete finished;
  }
}

}  // namespace

void run_on_screen(std::function<void()> action) {
  if (waiting_count >= MAX_WAITING) return;
  WaitingAction* added = new WaitingAction{std::move(action), newest_waiting};
  bool is_added = false;
  while (!is_added) is_added = newest_waiting.compare_exchange_weak(added->next, added);
  waiting_count++;
}

void screen_queue_start() {
  if (started) return;
  started = true;
  lv_timer_create(run_waiting, 10, nullptr);
}

// Starts the queue before PROS starts any tasks, because adding the timer while a frame is being drawn isn't safe either
[[maybe_unused]] const bool started_at_boot = (screen_queue_start(), true);

}  // namespace ez::view
