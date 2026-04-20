// #include <EEPROM.h>


// void flush_memory() {
//   model.temp_diff_for_turn_on[0] = 4.0;
//   model.temp_diff_for_turn_on[1] = 4.0;
//   model.temp_diff_for_turn_on[2] = 4.0;
//   model.temp_diff_for_turn_on[3] = 4.0;
//   model.temp_diff_for_turn_on[4] = 4.0;
//   model.temp_diff_for_turn_on[5] = 4.0;
//   model.temp_diff_for_turn_on[6] = 4.0;
//   model.epochs_per_index[0] = 0;
//   model.epochs_per_index[1] = 0;
//   model.epochs_per_index[2] = 0;
//   model.epochs_per_index[3] = 0;
//   model.epochs_per_index[4] = 0;
//   model.epochs_per_index[5] = 0;
//   model.epochs_per_index[6] = 0;

//   write_model_to_memory();
// }
// void load_next_seed() {
//   EEPROM.get(sizeof(float) * 14, seed);
//   seed++;
//   EEPROM.put(sizeof(float) * 14, seed);
// }
// void load_model_from_memory() {
//   int address = 0;
//   for (int i = 0; i < 7; i++) {
//     EEPROM.get(address, model.temp_diff_for_turn_on[i]);
//     address += sizeof(model.temp_diff_for_turn_on[i]);
//   }

//   for (int i = 0; i < 7; i++) {
//     EEPROM.get(address, model.epochs_per_index[i]);
//     address += sizeof(model.epochs_per_index[i]);
//   }
// }
// void write_model_to_memory() {
//   int address = 0;
//   for (int i = 0; i < 7; i++) {
//     EEPROM.put(address, model.temp_diff_for_turn_on[i]);
//     address += sizeof(model.temp_diff_for_turn_on[i]);
//   }

//   for (int i = 0; i < 7; i++) {
//     EEPROM.put(address, model.epochs_per_index[i]);
//     address += sizeof(model.epochs_per_index[i]);
//   }
// }
