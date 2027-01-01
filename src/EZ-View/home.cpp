/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at http://mozilla.org/MPL/2.0/.
*/

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "EZ-View/api.hpp"
#include "api.h"
#include "liblvgl/lvgl.h"
#include "robodash/core.h"

namespace ez::view {
namespace {

constexpr const char* SAVE_FILE = "/usd/ez_view_auton.txt";
constexpr int BUTTON_CHECK_TIME = 20;
constexpr int MOTOR_CHECK_TIME = 500;

constexpr int COOL_TEMPERATURE = 30;  // black at or below this
constexpr int HOT_TEMPERATURE = 55;   // full color at or above this, where motors start losing power
constexpr int UNPLUGGED = -1;

constexpr int SCREEN_WIDTH = 480;
constexpr int SCREEN_HEIGHT = 240;
constexpr int BAR_HEIGHT = 57;
constexpr int GAP = 5;
constexpr int NAME_WIDTH = 240;
constexpr int SCROLL_PAUSE = 250;

struct MotorTile {
  Motor motor;
  int temperature;
};

struct AutonButton {
  char port = 0;
  bool was_pressed = true;  // a button held down at boot doesn't count as a press
};

struct Grid {
  int columns, rows, tile_width, tile_height;
};

// The lists can't change after initialize(), so any task can read them. Everything else is only used by the screen task
// unless it's atomic.
std::vector<MotorTile> motor_tiles;
std::vector<Auton> auton_list;
std::atomic<bool> is_initialized{false};
std::atomic<int> selected{0};
std::atomic<int> accent_color{0xff93d5};
std::atomic<bool> auton_bar_changed{true};
std::atomic<bool> motors_changed{true};
AutonButton next_button, previous_button;
lv_obj_t* auton_bar = nullptr;
lv_obj_t* motor_grid = nullptr;

// ---- Saving ----

std::string first_line(const std::string& text) { return text.substr(0, text.find('\n')); }

// The whole name on one line. Autons can share a first line, so this tells them apart
std::string save_name(const Auton& auton) {
  std::string name = auton.name;
  for (char& letter : name) {
    if (letter == '\n' || letter == '\r') letter = ' ';
  }
  return name;
}

void selected_save() {
  FILE* file = fopen(SAVE_FILE, "w");
  if (file == nullptr) return;
  fputs(save_name(auton_list[selected]).c_str(), file);
  fclose(file);
}

void selected_load() {
  FILE* file = fopen(SAVE_FILE, "r");
  if (file == nullptr) return;
  std::string saved;
  for (int letter = fgetc(file); letter != EOF; letter = fgetc(file)) saved += static_cast<char>(letter);
  fclose(file);
  if (saved.empty()) return;

  for (int i = 0; i < static_cast<int>(auton_list.size()); i++) {
    if (save_name(auton_list[i]) != saved) continue;
    selected = i;
    return;
  }
  printf("EZ-View: the saved auton \"%s\" isn't in your list anymore, so the first one is selected\n", saved.c_str());
}

void selected_move(int amount) {
  int count = auton_list.size();
  if (count == 0) return;
  selected = (selected + amount + count) % count;
  selected_save();
  printf("Selected %s\n", auton_list[selected].name.c_str());
  auton_bar_changed = true;
}

// ---- Drawing ----

lv_color_t white() { return lv_color_hex(0xf3f5f9); }
lv_color_t gray() { return lv_color_hex(0x9aa2b0); }
lv_color_t accent() { return lv_color_hex(accent_color); }
lv_color_t text_color_on(lv_color_t background) {
  return lv_color_brightness(background) > 145 ? lv_color_hex(0x14080f) : white();
}

// The color across the wheel from the accent, so an unplugged motor never looks like a hot one
lv_color_t opposite_color() {
  lv_color_t color = accent();
  int sum = LV_MAX3(color.red, color.green, color.blue) + LV_MIN3(color.red, color.green, color.blue);
  return lv_color_make(sum - color.red, sum - color.green, sum - color.blue);
}

lv_obj_t* box_create(lv_obj_t* parent, int x, int y, int width, int height, lv_color_t color, int radius) {
  lv_obj_t* box = lv_obj_create(parent);
  lv_obj_remove_style_all(box);
  lv_obj_set_pos(box, x, y);
  lv_obj_set_size(box, width, height);
  lv_obj_set_style_bg_color(box, color, 0);
  lv_obj_set_style_bg_opa(box, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(box, radius, 0);
  lv_obj_remove_flag(box, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_remove_flag(box, LV_OBJ_FLAG_CLICKABLE);
  return box;
}

lv_obj_t* label_create(lv_obj_t* parent, const std::string& text, const lv_font_t* font, lv_color_t color) {
  lv_obj_t* label = lv_label_create(parent);
  lv_label_set_text(label, text.c_str());
  lv_obj_set_style_text_font(label, font, 0);
  lv_obj_set_style_text_color(label, color, 0);
  return label;
}

const lv_font_t* name_font(int width, int height) {
  if (height < 44) return &lv_font_montserrat_10;
  if (width >= 105 && height >= 60) return &lv_font_montserrat_18;
  return width >= 80 ? &lv_font_montserrat_14 : &lv_font_montserrat_12;
}

const lv_font_t* temperature_font(int width, int height) {
  int size = LV_MIN(height * 45 / 100, width * 40 / 100);
  if (size >= 48) return &lv_font_montserrat_48;
  if (size >= 40) return &lv_font_montserrat_40;
  if (size >= 30) return &lv_font_montserrat_30;
  if (size >= 24) return &lv_font_montserrat_24;
  if (size >= 20) return &lv_font_montserrat_20;
  return size >= 16 ? &lv_font_montserrat_16 : &lv_font_montserrat_14;
}

const lv_font_t* port_font(int width, int height) {
  if (width >= 105 && height >= 44) return &lv_font_montserrat_20;
  return width >= 80 && height >= 44 ? &lv_font_montserrat_16 : &lv_font_montserrat_12;
}

// Tries every column count and keeps the one with the nicest tile shape and the fewest empty spots
Grid grid_get(int count) {
  const int height = SCREEN_HEIGHT - BAR_HEIGHT;
  Grid best{1, 1, 0, 0};
  float best_score = INFINITY;
  for (int columns = 1; columns <= 7; columns++) {
    int rows = (count + columns - 1) / columns;
    float shape = (static_cast<float>(SCREEN_WIDTH) / columns) / (static_cast<float>(height) / rows);
    float score = std::fabs(shape - 1.35f) + 3.6f * (columns * rows - count) / count;
    if (score >= best_score) continue;
    best_score = score;
    best = {columns, rows, (SCREEN_WIDTH - GAP * (columns + 1)) / columns, (height - GAP * (rows + 1)) / rows};
  }
  return best;
}

void motor_tile_draw(const MotorTile& tile, int x, int y, int width, int height) {
  bool is_unplugged = tile.temperature == UNPLUGGED;
  int heat = (tile.temperature - COOL_TEMPERATURE) * 255 / (HOT_TEMPERATURE - COOL_TEMPERATURE);
  heat = LV_CLAMP(0, heat, 255);
  lv_color_t background = is_unplugged ? opposite_color() : lv_color_mix(accent(), lv_color_black(), heat);
  lv_color_t text_color = !is_unplugged && heat == 0 ? gray() : text_color_on(background);

  lv_obj_t* box = box_create(motor_grid, x, y, width, height, background, LV_MIN(width, height) / 6);
  if (!is_unplugged && heat < 60) {
    lv_obj_set_style_border_width(box, 1, 0);
    lv_obj_set_style_border_color(box, lv_color_hex(0x3a404c), 0);
  }
  lv_obj_t* name = label_create(box, tile.motor.name, name_font(width, height), text_color);
  lv_obj_align(name, LV_ALIGN_TOP_LEFT, width / 11, height < 60 ? 3 : height / 10);

  lv_obj_t* value;
  if (is_unplugged) {
    value = label_create(box, "port " + std::to_string(std::abs(tile.motor.port)), port_font(width, height), text_color);
    if (height >= 90 && width >= 100) {
      lv_obj_align(label_create(box, "unplugged", &lv_font_montserrat_14, text_color), LV_ALIGN_LEFT_MID, width / 11, 0);
    }
  } else {
    lv_color_t value_color = tile.temperature >= HOT_TEMPERATURE ? lv_color_hex(0xb00020) : text_color;
    value = label_create(box, std::to_string(tile.temperature) + "\u00b0", temperature_font(width, height), value_color);
  }
  lv_obj_align(value, LV_ALIGN_BOTTOM_LEFT, width / 11, -height / 14);
}

void motors_draw() {
  lv_obj_clean(motor_grid);
  int count = motor_tiles.size();
  if (count == 0) return;
  Grid grid = grid_get(count);
  for (int i = 0; i < count; i++) {
    int row = i / grid.columns;
    int in_row = LV_MIN(grid.columns, count - row * grid.columns);  // a short last row gets centered
    int left = (SCREEN_WIDTH - in_row * grid.tile_width - (in_row - 1) * GAP) / 2;
    int x = left + i % grid.columns * (grid.tile_width + GAP);
    int y = GAP + row * (grid.tile_height + GAP);
    motor_tile_draw(motor_tiles[i], x, y, grid.tile_width, grid.tile_height);
  }
}

void arrow_draw(int x, const char* symbol, lv_event_cb_t on_click) {
  lv_obj_t* arrow = box_create(auton_bar, x, 5, 84, 50, lv_color_hex(0x1c2029), 12);
  lv_obj_center(label_create(arrow, symbol, &lv_font_montserrat_24, white()));
  lv_obj_add_flag(arrow, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_style_bg_color(arrow, lv_color_mix(accent(), lv_color_black(), 150), LV_STATE_PRESSED);
  lv_obj_add_event_cb(arrow, on_click, LV_EVENT_CLICKED, nullptr);
}

// A name that doesn't fit scrolls in a loop, with a short pause at the start each time
void name_scroll(lv_obj_t* name) {
  static lv_anim_t pause;
  lv_anim_init(&pause);
  lv_anim_set_delay(&pause, SCROLL_PAUSE);
  lv_anim_set_repeat_delay(&pause, SCROLL_PAUSE);
  lv_anim_set_repeat_count(&pause, LV_ANIM_REPEAT_INFINITE);
  lv_obj_set_style_anim(name, &pause, 0);
  lv_label_set_long_mode(name, LV_LABEL_LONG_SCROLL_CIRCULAR);
  lv_obj_set_width(name, NAME_WIDTH);
}

void auton_bar_draw() {
  lv_obj_clean(auton_bar);
  lv_obj_t* middle = box_create(auton_bar, 94, 5, 292, 50, lv_color_black(), 0);
  if (auton_list.empty()) {
    lv_obj_center(label_create(middle, "No autons added", &lv_font_montserrat_18, gray()));
    return;
  }
  const Auton& auton = auton_list[selected];
  lv_obj_t* name = label_create(middle, first_line(auton.name), &lv_font_montserrat_24, accent());
  lv_obj_update_layout(name);
  if (lv_obj_get_width(name) > NAME_WIDTH) name_scroll(name);
  lv_obj_align(name, LV_ALIGN_TOP_MID, 0, 2);
  if (auton.color != NO_COLOR) {
    lv_obj_align_to(box_create(middle, 0, 0, 14, 14, lv_color_hex(auton.color), 7), name, LV_ALIGN_OUT_LEFT_MID, -10, 0);
  }
  std::string position = std::to_string(selected + 1) + " of " + std::to_string(auton_list.size());
  lv_obj_align(label_create(middle, position, &lv_font_montserrat_12, gray()), LV_ALIGN_BOTTOM_MID, 0, -2);
  arrow_draw(5, LV_SYMBOL_LEFT, [](lv_event_t*) { selected_move(-1); });
  arrow_draw(391, LV_SYMBOL_RIGHT, [](lv_event_t*) { selected_move(1); });
}

// ---- Updating ----

bool is_touched() {
  lv_indev_t* touchscreen = lv_indev_get_next(nullptr);
  return touchscreen != nullptr && lv_indev_get_state(touchscreen) == LV_INDEV_STATE_PRESSED;
}

bool is_new_press(AutonButton& button) {
  if (button.port == 0) return false;
  bool is_pressed = pros::c::adi_digital_read(button.port) == 1;
  bool is_new = is_pressed && !button.was_pressed;
  button.was_pressed = is_pressed;
  return is_new;
}

void buttons_check(lv_timer_t*) {
  bool is_next = is_new_press(next_button), is_previous = is_new_press(previous_button);
  if (pros::competition::is_connected() && !pros::competition::is_disabled()) return;
  if (is_next) selected_move(1);
  if (is_previous) selected_move(-1);
}

void motors_check(lv_timer_t*) {
  for (MotorTile& tile : motor_tiles) {
    double reading = pros::c::motor_get_temperature(std::abs(tile.motor.port));
    int temperature = std::isfinite(reading) ? static_cast<int>(reading) : UNPLUGGED;
    if (temperature == tile.temperature) continue;
    tile.temperature = temperature;
    motors_changed = true;
  }
}

// Waits until nobody is touching the screen, because replacing a button during a press loses the press
void redraw_check(lv_timer_t*) {
  if (is_touched()) return;
  if (motors_changed.exchange(false)) motors_draw();
  if (auton_bar_changed.exchange(false)) auton_bar_draw();
}

void home_create() {
  rd_view_t* view = rd_view_create("Home");
  rd_view_hide_menu_button(view);  // it would cover the right arrow
  lv_obj_t* home_page = box_create(rd_view_obj(view), 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, lv_color_black(), 0);
  lv_obj_add_flag(home_page, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(home_page, [](lv_event_t*) { rd_menu_open(); }, LV_EVENT_CLICKED, nullptr);
  auton_bar = box_create(home_page, 0, 0, SCREEN_WIDTH, BAR_HEIGHT, lv_color_black(), 0);
  motor_grid = box_create(home_page, 0, BAR_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT - BAR_HEIGHT, lv_color_black(), 0);
  rd_view_focus(view);

  motors_check(nullptr);
  redraw_check(nullptr);
  lv_timer_create(buttons_check, BUTTON_CHECK_TIME, nullptr);
  lv_timer_create(redraw_check, BUTTON_CHECK_TIME, nullptr);
  lv_timer_create(motors_check, MOTOR_CHECK_TIME, nullptr);
}

bool is_too_late(const char* function) {
  if (is_initialized) printf("EZ-View: call %s() before initialize(), this call did nothing\n", function);
  return is_initialized;
}

}  // namespace

void motors_add(std::vector<Motor> motors) {
  if (is_too_late("motors_add")) return;
  for (const Motor& motor : motors) motor_tiles.push_back({motor, UNPLUGGED});
}

void autons_add(std::vector<Auton> autons) {
  if (is_too_late("autons_add")) return;
  auton_list.insert(auton_list.end(), autons.begin(), autons.end());
}

void auton_buttons_set(char next, char previous) {
  if (is_too_late("auton_buttons_set")) return;
  next_button.port = next;
  previous_button.port = previous;
  for (char port : {next, previous}) {
    if (port != 0) pros::c::adi_port_set_config(port, pros::E_ADI_DIGITAL_IN);
  }
}

void color_set(int color) {
  accent_color = color;
  motors_changed = true;
  auton_bar_changed = true;
}

void initialize() {
  if (is_initialized.exchange(true)) return;
  if (!auton_list.empty()) selected_load();
  run_on_screen(home_create);
}

void auton_run() {
  if (auton_list.empty()) {
    printf("EZ-View: there are no autons to run, add some with autons_add()\n");
    return;
  }
  const Auton& auton = auton_list[selected];
  printf("Running %s\n", auton.name.c_str());
  if (auton.action) auton.action();
}

}  // namespace ez::view
