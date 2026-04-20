


void interact_incubator() {
  if (button_pressed) {
    mode_state ^= 0b1;
  }

  if (mode_state == 1
  && rotation_steps != 0) {
    target_temperature += static_cast<float>(rotation_steps) * 0.5;
    if (target_temperature < MIN_TEMPERATURE) {
      target_temperature = MIN_TEMPERATURE;
    } else if (target_temperature > MAX_TEMPERATURE) {
      target_temperature = MAX_TEMPERATURE;
    }
  }

  button_pressed = false;
  rotation_steps = 0;
}

void update_incubator(float previous_temperature, float current_temperature, float target_temperature) {
  heater(get_action(previous_temperature, current_temperature, target_temperature));
}

void display_incubator() {
  if (mode_state == 0) {
    sevseg.setNumberF(current_temperature, 1);
  } else if (mode_state == 1) {
    if (target_temperature > 100.0) {
      sevseg.setNumberF(target_temperature, 1);
    } else {
      const uint8_t first_seg = digit_to_seg[static_cast<int>(target_temperature) / 10];
      const uint8_t second_seg = digit_to_seg[(static_cast<int>(target_temperature) / 1) % 10] | dot_segment;
      const uint8_t third_seg = digit_to_seg[(static_cast<int>(target_temperature * 10)) % 10];

      const uint8_t segs[4] = { first_seg, second_seg, third_seg, letter_small_c_segment };

      sevseg.setSegments(segs);
    }
  } else {
    display_error_code(4);
  }
}
