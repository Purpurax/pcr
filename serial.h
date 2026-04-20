#include <Streaming.h>

#include "util.h"

enum SerialCommand {
  EMPTY_SERIAL_COMMAND,
  GET_MODE,
  GET_STATE,
  FLUSH_MEMORY,
  GET_MODEL,
  GET_TARGET_TEMPERATURE,
  GET_CURRENT_TEMPERATURE
};

// const String serial_help = "Commands: m=mode, s=state, f=flush memory, r=retrieve model, t=target temp, c=current temp, h=help";
const String serial_help = "Commands: m=mode, s=state, t=target temp, c=current temp, h=help";

SerialCommand serial_command = SerialCommand::EMPTY_SERIAL_COMMAND;


void check_for_serial() {
  if (!Serial) return;

  if (Serial.available()) {
    char command = Serial.read();
    while (Serial.available()) Serial.read();  // Clear buffer

    if (command == 'm') {
      serial_command = SerialCommand::GET_MODE;
    } else if (command == 's') {
      serial_command = SerialCommand::GET_STATE;
    } else if (command == 'f') {
      serial_command = SerialCommand::FLUSH_MEMORY;
    } else if (command == 'r') {
      serial_command = SerialCommand::GET_MODEL;
    } else if (command == 't') {
      serial_command = SerialCommand::GET_TARGET_TEMPERATURE;
    } else if (command == 'c') {
      serial_command = SerialCommand::GET_CURRENT_TEMPERATURE;
    } else {
      Serial.println(serial_help);
    }
  }
}

void execute_serial(float current_temperature, float target_temperature) {
  if (serial_command == SerialCommand::GET_MODE) {
    Serial.print("Mode: ");
    if (current_mode == Mode::NOTHING) Serial.println("NOTHING");
    else if (current_mode == Mode::PCR) Serial.println("PCR");
    else if (current_mode == Mode::INCUBATOR) Serial.println("INCUBATOR");
    else if (current_mode == Mode::LEARNING) Serial.println("LEARNING");
  } else if (serial_command == SerialCommand::GET_STATE) {
    Serial << "State: " << mode_state << endl;
  // } else if (serial_command == SerialCommand::GET_STATE) {
  //   flush_memory();
  //   load_model_from_memory();
  //   Serial << "Memory flushed!" << endl;
  // } else if (serial_command == SerialCommand::GET_STATE) {
  //   Serial << "Model temp diff for turn on: [";

  //   for (int i = 0; i < 7; i++) {
  //     Serial << model.temp_diff_for_turn_on[i];
  //     if (i != 6) {
  //       Serial << ", ";
  //     }
  //   }
  //   Serial << "]" << endl;

  //   Serial << "  with epochs for temp diffs: [";

  //   for (int i = 0; i < 7; i++) {
  //     Serial << model.epochs_per_index[i];
  //     if (i != 6) {
  //       Serial << ", ";
  //     }
  //   }
  //   Serial << "]" << endl;

  //   Serial << "  with seed: " << seed << endl;
  } else if (serial_command == SerialCommand::GET_TARGET_TEMPERATURE) {
    Serial << "Target temp: " << target_temperature << " C" << endl;
  } else if (serial_command == SerialCommand::GET_CURRENT_TEMPERATURE) {
    Serial << "Current temp: " << current_temperature << " C" << endl;
  } else {
    Serial.println(serial_help);
  }
}

void serial_setup() {
  Serial.begin(9600);
}
