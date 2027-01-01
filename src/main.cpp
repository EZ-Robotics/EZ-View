#include "main.h"

#include "EZ-View/screen_queue.hpp"
#include "robodash/api.h"

// Test program for the screen freeze. Three tasks print and switch pages nonstop while you tap the screen.

rd::Selector selector({
    {"Red left", [] { printf("Ran red left\n"); }, "", 0},
    {"Red right", [] { printf("Ran red right\n"); }, "", 30},
    {"Blue left", [] { printf("Ran blue left\n"); }, "", 220},
    {"Skills", [] { printf("Ran skills\n"); }},
});
rd::Console console;

// Task 1 switches pages every 5 seconds, task 2 changes the auton every 10
void print_forever(void* param) {
  int id = (int)param;
  for (int i = 0;; i++) {
    console.printf("task %d line %d time %d\n", id, i, (int)pros::millis());
    if (id == 1 && i % 250 == 249) (i / 250) % 2 ? console.focus() : selector.focus();
    if (id == 2 && i % 500 == 499) selector.next_auton();
    pros::delay(20);
  }
}

void initialize() {
  for (int id = 1; id <= 3; id++) pros::Task(print_forever, (void*)id, "print test");
}

void disabled() {}

void competition_initialize() {}

void autonomous() { selector.run_auton(); }

void opcontrol() {
  while (true) {
    console.println("opcontrol");
    pros::delay(20);
  }
}
