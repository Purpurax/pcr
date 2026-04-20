/*
 * Sustaining is done by tweaking the cooldown time between regular heat times
 *
 * Boosting is done by tweaking the heat time and 10s are required for effects to become visible
*/

struct Instruction {
  unsigned long heat_time;
  unsigned long cooldown_time;
  bool sustain;
};

enum HeatState {
  UNCLEAR,
  COOLDOWN,
  INSTRUCTION_HEAT,
  INSTRUCTION_COOLDOWN
};

const long SUSTAINING_HEAT_TIME = 1000;
const long BOOSTING_COOLDOWN_TIME = 12000;
const float ACCURACY_AIM = 1.0;
const float TEMP_SENSOR_OFF = 0.0;
const float MIN_TARGET_TEMPERATURE = 30.0;
const float MAX_TARGET_TEMPERATURE = 150.0;

Instruction current_instruction = { 0, 0, false };
HeatState heat_state = HeatState::UNCLEAR;
unsigned long last_action_change = millis();


float get_overshoot_of_heating(float current_temperature, float target_temperature) {
  return ((target_temperature - current_temperature) + 25.0) / 10.0;
}

long get_heat_time_for_boosting(float current_temperature, float target_temperature) {
  float actual_target_temperature = target_temperature - get_overshoot_of_heating(current_temperature, target_temperature);
  float actual_temperature_rise = actual_target_temperature - current_temperature;

  return static_cast<unsigned long>((20000.0 / 6.0) * (actual_temperature_rise + 3.0)); // 20000.0 / 11.0 factor through function estimation
}

long get_cooldown_time_for_sustaining(float current_temperature, float target_temperature) {
  return static_cast<unsigned long>((250000.0 * PI) / (target_temperature - 30.0));
}

bool get_action(float previous_temperature, float current_temperature, float target_temperature) {
  if (previous_temperature == TEMP_SENSOR_OFF
  || current_temperature == TEMP_SENSOR_OFF
  || target_temperature < MIN_TARGET_TEMPERATURE
  || target_temperature > MAX_TARGET_TEMPERATURE) {
    return false;
  }


  if (heat_state == HeatState::UNCLEAR) {
    // Wait for cooldown
    if (previous_temperature > current_temperature) {
      heat_state = HeatState::COOLDOWN;
      return false;
    }

    return false;
  } else if (heat_state == HeatState::COOLDOWN) {
    // Decide whether to boost, sustain, or do nothing
    if (current_temperature > target_temperature + ACCURACY_AIM) {
      return false;
    } else if (current_temperature > target_temperature - ACCURACY_AIM) {
      unsigned long cooldown_time = get_cooldown_time_for_sustaining(current_temperature, target_temperature);
      current_instruction = { SUSTAINING_HEAT_TIME, cooldown_time, true };
    } else {
      unsigned long heat_time = get_heat_time_for_boosting(current_temperature, target_temperature);
      current_instruction = { heat_time, BOOSTING_COOLDOWN_TIME, false };
    }

    heat_state = HeatState::INSTRUCTION_HEAT;
    last_action_change = millis();
    return true;
  } else if (heat_state == HeatState::INSTRUCTION_HEAT) {
    if (millis() - last_action_change <= current_instruction.heat_time) {
      return true;
    }

    heat_state = HeatState::INSTRUCTION_COOLDOWN;
    last_action_change = millis();

    return false;
  } else if (heat_state == HeatState::INSTRUCTION_COOLDOWN) {
    if (millis() - last_action_change <= current_instruction.cooldown_time) {
      return false;
    }

    if (current_instruction.sustain) {
      heat_state = HeatState::COOLDOWN;
    } else {
      heat_state = HeatState::UNCLEAR;
    }

    return false;
  }
}
