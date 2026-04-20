/*
  PCR has the following protocol https://www.protocols.io/view/2-step-polymerase-chain-reaction-pcr-7zrhp56.pdf
  - Initial 94C 2min
  - Repeat 35 times:
    - Denaturation 94C 30sec
    - Alignment 50C 30sec
    - Extension 72C 2min
  - Final Extension 72C 6min

  Theoretical Time minumum for process 148min < 3h

  The length limitation is at most 3kbp
*/

struct Goal {
  float target_temperature;
  unsigned long upkeep_time;
};
enum Phase {
  SETUP,
  WAITING_FOR_USER,
  INITIAL,
  CYCLE_DEN,
  CYCLE_ALI,
  CYCLE_EXT,
  FINAL_EXT,
  PHASE_COOLDOWN
};

const float TUBE_TEMPERATURE_LOSS = 2.0; // Increase target by this as the tube's contents are not exactly what sensor is reading (heuristic)
const float ACCURACY_AIM_TARGET_TEMPERATURE = 2.0; // Timer of protocol time starts at current = target - accuracy
const float SETUP_TEMPERATURE = 95.0;
const int CYCLE_COUNT_TARGET = 35;

const Goal INITIAL_GOAL =         { 94.0, 2*60*1000UL };

const Goal DENATURATION_GOAL =    { 94.0, 30*1000UL };
const Goal ALIGNMENT_GOAL =       { 50.0, 30*1000UL };
const Goal EXTENSION_GOAL =       { 72.0, 2*60*1000UL };

const Goal FINAL_EXTENSION_GOAL = { 72.0, 6*60*1000UL };


unsigned long target_upkeep_time = 0;
Phase current_phase = Phase::SETUP;
unsigned long last_mode_change = millis();
bool user_notified_about_starting_pcr = false;
unsigned long time_target_reached = millis();

int cycle_count = 0;


void next_phase() {
  time_target_reached = 0;

  switch (current_phase) {
    case SETUP:
      current_phase = WAITING_FOR_USER;
      break;
    case WAITING_FOR_USER:
      current_phase = INITIAL;
      break;
    case INITIAL:
      current_phase = CYCLE_DEN;
      break;
    case CYCLE_DEN:
      current_phase = CYCLE_ALI;
      break;
    case CYCLE_ALI:
      current_phase = CYCLE_EXT;
      break;
    case CYCLE_EXT:
      cycle_count++;
      if (cycle_count >= CYCLE_COUNT_TARGET) {
        current_phase = FINAL_EXT;
      } else {
        current_phase = CYCLE_DEN;
      }
      break;
    case FINAL_EXT:
      current_phase = PHASE_COOLDOWN;
      break;
    case PHASE_COOLDOWN:
      current_phase = PHASE_COOLDOWN;
      break;
  }
}

void interact_pcr() {
  if (current_phase == WAITING_FOR_USER
  && button_pressed) {
    time_target_reached = 0;
    next_phase();
  } else if ((current_phase == CYCLE_DEN
  || current_phase == CYCLE_ALI
  || current_phase == CYCLE_EXT)) {
    if (rotation_steps > 0) {
      mode_state = mode_state == 2 ? 0 : mode_state + 1;
    } else if (rotation_steps < 0) {
      mode_state = mode_state == 0 ? 2 : mode_state - 1;
    }
  }

  button_pressed = false;
  rotation_steps = 0;
}

void update_pcr() {
  switch (current_phase) {
    case SETUP:
      target_temperature = SETUP_TEMPERATURE;
      target_upkeep_time = 0;
      if (time_target_reached != 0) {
        buzz();
        next_phase();
      }
      break;
    case WAITING_FOR_USER:
      target_temperature = SETUP_TEMPERATURE;
      target_upkeep_time = 0;
      break;
    case INITIAL:
      target_temperature = INITIAL_GOAL.target_temperature;
      target_upkeep_time = INITIAL_GOAL.upkeep_time;
      if (time_target_reached != 0
      && millis() - time_target_reached > target_upkeep_time) {
        next_phase();
      }
      break;
    case CYCLE_DEN:
      target_temperature = DENATURATION_GOAL.target_temperature;
      target_upkeep_time = DENATURATION_GOAL.upkeep_time;
      if (time_target_reached != 0
      && millis() - time_target_reached > target_upkeep_time) {
        next_phase();
      }
      break;
    case CYCLE_ALI:
      target_temperature = ALIGNMENT_GOAL.target_temperature;
      target_upkeep_time = ALIGNMENT_GOAL.upkeep_time;
      if (time_target_reached != 0
      && millis() - time_target_reached > target_upkeep_time) {
        next_phase();
      }
      break;
    case CYCLE_EXT:
      target_temperature = EXTENSION_GOAL.target_temperature;
      target_upkeep_time = EXTENSION_GOAL.upkeep_time;
      if (time_target_reached != 0
      && millis() - time_target_reached > target_upkeep_time) {
        next_phase();
      }
      break;
    case FINAL_EXT:
      target_temperature = FINAL_EXTENSION_GOAL.target_temperature;
      target_upkeep_time = FINAL_EXTENSION_GOAL.upkeep_time;
      if (time_target_reached != 0
      && millis() - time_target_reached > target_upkeep_time) {
        penta_buzz();
        next_phase();
      }
      break;
    case PHASE_COOLDOWN:
      target_temperature = 0.0;
      target_upkeep_time = 0;
      break;
  }

  if (time_target_reached == 0
  && current_temperature != 0.0
  && current_temperature < target_temperature + ACCURACY_AIM_TARGET_TEMPERATURE
  && current_temperature > target_temperature - ACCURACY_AIM_TARGET_TEMPERATURE) {
    time_target_reached = millis();
  }
  
  heater(get_action(previous_temperature, current_temperature, target_temperature));
}

int last_runtime_secs_update = millis() / 1000;

void display_pcr() {
  const int runtime_in_secs = millis() / 1000;
  
  if (runtime_in_secs != last_runtime_secs_update) {
    last_runtime_secs_update = millis() / 1000;
    Serial << millis()
         << " | Temp: " << current_temperature << "C"
         << " | Target: " << target_temperature << "C"
         << " | Upkeep: " << target_upkeep_time / 1000UL << "s"
         << " | Cycle: " << cycle_count
         << " | Heater: " << get_heater()
         << " | Phase: " << current_phase
         << endl;
    }

  switch (current_phase) {
    case SETUP:
      if (runtime_in_secs % 4 <= 1) {
        sevseg.setNumberF(current_temperature, 1);
      } else {
        sevseg.setSegments(prep_segs);
      }
      return;
    case WAITING_FOR_USER:
      sevseg.setSegments(ready_segs);
      return;
    case PHASE_COOLDOWN:
      if (runtime_in_secs % 4 <= 1) {
        sevseg.setNumberF(current_temperature, 1);
      } else {
        sevseg.setSegments(done_segs);
      }
      return;
  }

  uint8_t first_segment = 0b0;
  switch (current_phase) {
    case INITIAL:
      first_segment = top_dash_segment;
      break;
    case CYCLE_DEN:
      first_segment = upper_square_loading_segment[(runtime_in_secs / 1) % sizeof(upper_square_loading_segment)];
      break;
    case CYCLE_ALI:
      first_segment = lower_square_loading_segment[(runtime_in_secs / 1) % sizeof(lower_square_loading_segment)];
      break;
    case CYCLE_EXT:
      first_segment = full_square_loading_segment[(runtime_in_secs / 1) % sizeof(full_square_loading_segment)];
      break;
    case FINAL_EXT:
      first_segment = bottom_dash_segment;
      break;
  }


  if (mode_state == 0) {
    const uint8_t segments[4] = {
      first_segment,
      digit_to_seg[static_cast<int>(current_temperature) / 10],
      digit_to_seg[(static_cast<int>(current_temperature) / 1) % 10] | dot_segment,
      digit_to_seg[(static_cast<int>(current_temperature * 10)) % 10]
    };
    sevseg.setSegments(segments);
  } else if (mode_state == 1) {
    const uint8_t segments[4] = {
      first_segment,
      digit_to_seg[(static_cast<int>(target_temperature) / 10) % 10],
      digit_to_seg[static_cast<int>(target_temperature) % 10],
      target_temperature > 100.0 ? letter_t_segment | dot_segment : letter_t_segment
    };
    sevseg.setSegments(segments);
  } else if (mode_state == 2) {
    const uint8_t segments[4] = {
      first_segment,
      digit_to_seg[(static_cast<int>(cycle_count) / 10) % 10],
      digit_to_seg[static_cast<int>(cycle_count) % 10],
      letter_small_c_segment
    };
    sevseg.setSegments(segments);
  } else {
    display_error_code(3);
  }
}
