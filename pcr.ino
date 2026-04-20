#include "logic.h"
#include "util.h"
#include "memory.h"
#include "sensors.h"
#include "actuators.h"
#include "pcr_mode.h"
#include "incubator_mode.h"
#include "learning_mode.h"


void interact_mode_select() {
  if (button_pressed) {
    button_pressed = false;
    triple_buzz();

    if (mode_state == 0) {
      mode_state = 0;
      current_mode = Mode::PCR;
    } else if (mode_state == 1) {
      mode_state = 0;
      current_mode = Mode::INCUBATOR;
    } else if (mode_state == 2) {
      mode_state = 0;
      current_mode = Mode::LEARNING;
    }
  } else if (rotation_steps > ROTATION_SENSITIVITY) {
    rotation_steps = 0;
    mode_state = mode_state == 2 ? 0 : mode_state + 1;
  } else if (rotation_steps < -ROTATION_SENSITIVITY) {
    rotation_steps = 0;
    mode_state = mode_state == 0 ? 2 : mode_state - 1;
  }
}

void display_mode_select() {
  if (mode_state == 0) {
    sevseg.setSegments(pcr_mode_segs);
  } else if (mode_state == 1) {
    sevseg.setSegments(incubator_mode_segs);
  } else if (mode_state == 2) {
    sevseg.setSegments(learning_mode_segs);
  } else {
    display_error_code(2);
  }
}


void interact() {
  if (current_mode == Mode::NOTHING) {
    interact_mode_select();
  } else if (current_mode == Mode::PCR) {
    interact_pcr();
  } else if (current_mode == Mode::INCUBATOR) {
    interact_incubator();
  } else if (current_mode == Mode::LEARNING) {
    interact_learning();
  }
}

void update() {
  if (current_mode == Mode::PCR) {
    update_pcr();
  } else if (current_mode == Mode::INCUBATOR) {
    update_incubator(previous_temperature, current_temperature, target_temperature);
  } else if (current_mode == Mode::LEARNING) {
    update_learning();
  }
}

void display() {
  if (current_mode == Mode::NOTHING) {
    display_mode_select();
  } else if (current_mode == Mode::PCR) {
    display_pcr();
  } else if (current_mode == Mode::INCUBATOR) {
    display_incubator();
  } else if (current_mode == Mode::LEARNING) {
    display_learning();
  } else {
    display_error_code(1);
  }
}


void setup() {
  // load_model_from_memory();
  // load_next_seed();
  // randomSeed(seed);

  sensor_setup();
  actuator_setup();
  serial_setup();
}


void loop() {
  check_sensors();

  interact();
  update();
  display();

  actuator_loop();
}
