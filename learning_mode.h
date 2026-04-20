
void interact_learning() {
  if (button_pressed || rotation_steps != 0) {
    button_pressed = false;
    rotation_steps = 0;
    buzz();
  }
}

void update_learning() {
  
}

void display_learning() {
  sevseg.setSegments(dashes_segs);
}

// void interact_learning() {
//   if (button_pressed) {
//     if (mode_state == 0) {
//       mode_state = 1;
//     } else if (mode_state == 1) {
//       mode_state = 2;
//     } else {
//       mode_state = 0;
//     }
//   }
// }

// void update_learning() {
//   if (millis() - last_iteration_update < ITERATION_UPDATE_PERIOD) {
//     return;
//   }

//   last_iteration_update = millis();

//   if (get_heater() && millis() - last_temperature_update > REQUIRED_TEMPERATURE_RECENCY) {
//     heater(false);
//   }

//   if (iteration_timestep == 0) {
//     int max_epoch = 0;
//     for (int i = 0; i < 7; i++) {
//       if (model.epochs_per_index[i] > max_epoch) {
//         max_epoch = model.epochs_per_index[i];
//       }
//     }

//     int index_priority_for_training[7] = { 0, 0, 0, 0, 0, 0, 0 };
//     for (int i = 0; i < 7; i++) {
//       index_priority_for_training[i] = max_epoch - model.epochs_per_index[i] + 1;
//     }

//     int priority_sum = 0;
//     for (int i = 0; i < 7; i++) {
//       priority_sum += index_priority_for_training[i];
//     }

//     int random_index_range = random(20000) % priority_sum;
//     int cummulative = 0;
//     for (int i = 0; i < 7; i++) {
//       cummulative += index_priority_for_training[i];
//       if (random_index_range < cummulative) {
//         model_index_being_trained = i;
//         break;
//       }
//     }

//     if (model_index_being_trained == 0) {
//       target_temperature = 40.0;
//     } else if (model_index_being_trained == 1) {
//       target_temperature = 50.0;
//     } else if (model_index_being_trained == 2) {
//       target_temperature = 60.0;
//     } else if (model_index_being_trained == 3) {
//       target_temperature = 70.0;
//     } else if (model_index_being_trained == 4) {
//       target_temperature = 80.0;
//     } else if (model_index_being_trained == 5) {
//       target_temperature = 90.0;
//     } else if (model_index_being_trained == 6) {
//       target_temperature = 100.0;
//     }

//     target_temperature += ((random(101) / 10.0) - 5.0);

//     iteration_max_temperature = 0.0;
//     average_max_temperature = 0.0;
//     iteration_timestep++;
//     return;
//   } else if (iteration_timestep == MAX_TIMESTEP_PER_EPISODE) {
//     float old_estimate = model.temp_diff_for_turn_on[model_index_being_trained];
//     float new_estimate = average_max_temperature - target_temperature;

//     model.temp_diff_for_turn_on[model_index_being_trained] = (1 - LEARNING_RATE) * old_estimate + LEARNING_RATE * new_estimate;
//     model.epochs_per_index[model_index_being_trained]++;
//     write_model_to_memory();

//     buzz();

//     iteration_timestep++;
//     return;
//   } else if (iteration_timestep == MAX_TIMESTEP_PER_EPISODE + 1) { // cooldown to 30 deg
//     if (get_heater()) {
//       heater(false);
//     }
    
//     if (current_temperature < 35.0) {
//       iteration_timestep = 0;
//     }
//     return;
//   }

//   if (current_temperature > iteration_max_temperature) {
//     iteration_max_temperature = current_temperature;
//   }

//   if (current_temperature < target_temperature - model.temp_diff_for_turn_on[model_index_being_trained]) {
//     heater(true);

//     if (iteration_max_temperature > target_temperature) {
//       if (iteration_timestep >= TIMESTEP_TO_START_LEARNING) {
//         if (iteration_timestep != 0) {
//           average_max_temperature *= static_cast<float>(iteration_timestep);
//         }
//         average_max_temperature += iteration_max_temperature;
//         average_max_temperature /= static_cast<float>(iteration_timestep + 1);
//       }

//       iteration_max_temperature = current_temperature;
//       iteration_timestep++;
//     }
//   } else {
//     if (get_heater()) {
//       heater(false);
//     }
//   }
// }

// void display_learning() {
//   if (mode_state == 0) {
//     sevseg.setNumberF(current_temperature, 1);
//   } else if (mode_state == 1) {
//     const uint8_t first_seg = 0b01111000;
//     const uint8_t second_seg = digit_to_seg[static_cast<int>(target_temperature) / 100];
//     const uint8_t third_seg = digit_to_seg[(static_cast<int>(target_temperature) / 10) % 10];
//     const uint8_t fourth_seg = digit_to_seg[(static_cast<int>(target_temperature) / 1) % 10];

//     const uint8_t segs[4] = { first_seg, second_seg, third_seg, fourth_seg };

//     sevseg.setSegments(segs);
//   } else {
//     sevseg.setNumber(iteration_timestep);
//   }
// }
