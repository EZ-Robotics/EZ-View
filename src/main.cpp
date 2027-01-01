#include "main.h"

#include "EZ-View/api.hpp"

void red_left() { printf("Ran red left\n"); }
void red_right() { printf("Ran red right\n"); }
void blue_left() { printf("Ran blue left\n"); }
void blue_right() { printf("Ran blue right\n"); }
void skills() { printf("Ran skills\n"); }

void initialize() {
  ez::view::motors_add({
      {"Left F", 1},
      {"Left M", 2},
      {"Left B", 3},
      {"Right F", -11},
      {"Right M", -12},
      {"Right B", -13},
      {"Intake", 6},
      {"Lift", 9},
  });
  ez::view::autons_add({
      {"Red left", red_left, ez::view::RED},
      {"Red right", red_right, ez::view::RED},
      {"Blue left", blue_left, ez::view::BLUE},
      {"Blue right", blue_right, ez::view::BLUE},
      {"Skills", skills},
  });
  ez::view::auton_buttons_set('A');
  ez::view::initialize();
}

void disabled() {}

void competition_initialize() {}

void autonomous() { ez::view::auton_run(); }

void opcontrol() {
  while (true) {
    pros::delay(20);
  }
}
