#include <SevSeg.h>
#include "sensors.h"

/* Constants digit display */
const uint8_t digit_to_seg[] = {
  //PGFEDCBA  Segments      8-segment map:
  0b00111111,  // 0    '0'         AAA
  0b00000110,  // 1    '1'        F   B
  0b01011011,  // 2    '2'        F   B
  0b01001111,  // 3    '3'         GGG
  0b01100110,  // 4    '4'        E   C
  0b01101101,  // 5    '5'        E   C
  0b01111101,  // 6    '6'         DDD  P
  0b00000111,  // 7    '7'
  0b01111111,  // 8    '8'
  0b01101111,  // 9    '9'
};

/* General Segments */
const uint8_t pcr_mode_segs[4] = { 0b00000001, 0b01110011, 0b01011000, 0b01010000 };
const uint8_t incubator_mode_segs[4] = { 0b01000000, 0b00000110, 0b01010100, 0b01011000 };
const uint8_t learning_mode_segs[4] = { 0b00001000, 0b00111000, 0b01010000, 0b01010100 };

const uint8_t pcr_mode_setup_step_segs[4] = { 0b00000001, 0b01110011, 0b01010000, 0b01111001 };
const uint8_t pcr_mode_final_step_segs[4] = { 0b00000001, 0b01111001, 0b01010100, 0b01011110 };

const uint8_t dashes_segs[4] = { 0b01000000, 0b01000000, 0b01000000, 0b01000000 };

/* PCR specific segments */
const uint8_t prep_segs[4] = { 0b01110011, 0b01010000, 0b01111001, 0b01110011 };
const uint8_t pcr_phase_segments[5] = { 0b00000001, 0b00011100, 0b00100011, 0b00001000 };
const uint8_t pcr_internal_mode_segments[3] = { 0b01011000, 0b01110000, 0b00011100 };

const uint8_t dot_segment = 0b10000000;
const uint8_t top_dash_segment = 0b00000001;
const uint8_t middle_dash_segment = 0b01000000;
const uint8_t bottom_dash_segment = 0b00001000;
const uint8_t letter_t_segment = 0b01111000;
const uint8_t letter_small_c_segment = 0b01011000;

const uint8_t ready_segs[4] = { 0b01010000, 0b01111001, 0b01011110, 0b11101110 };
const uint8_t done_segs[4] = { 0b11011110, 0b11011100, 0b11010100, 0b11111001 };



const uint8_t upper_square_loading_segment[4] = { 0b00000011, 0b01000010, 0b01100000, 0b00100001 };
const uint8_t lower_square_loading_segment[4] = { 0b01000100, 0b00001100, 0b00011000, 0b01010000 };
const uint8_t full_square_loading_segment[6] = { 0b00000111, 0b00001110, 0b00011100, 0b00111000, 0b00110001, 0b00100011 };

const uint8_t full_segment_progression_top_down_segment[8] = { 0b00000001, 0b00000011, 0b00100011, 0b01100011, 0b01100111, 0b01110111, 0b01111111, 0b11111111 };
const uint8_t full_segment_progression_bottom_up_segment[8] = { 0b00001000, 0b10001000, 0b10011000, 0b10011100, 0b11011100, 0b11111100, 0b11111110, 0b11111111 };
const uint8_t loading_bar[12][4] = {
  { 0b10111001, 0b10001001, 0b10001001, 0b00001111 },
  { 0b11111001, 0b10001001, 0b10001001, 0b00001111 },
  { 0b11111111, 0b10001001, 0b10001001, 0b00001111 },
  { 0b11111111, 0b10111001, 0b10001001, 0b00001111 },
  { 0b11111111, 0b11111001, 0b10001001, 0b00001111 },
  { 0b11111111, 0b11111111, 0b10001001, 0b00001111 },
  { 0b11111111, 0b11111111, 0b10111001, 0b00001111 },
  { 0b11111111, 0b11111111, 0b11111001, 0b00001111 },
  { 0b11111111, 0b11111111, 0b11111111, 0b00001111 },
  { 0b11111111, 0b11111111, 0b11111111, 0b00111001 },
  { 0b11111111, 0b11111111, 0b11111111, 0b01111001 },
  { 0b11111111, 0b11111111, 0b11111111, 0b01111111 }
};


/* Digit display */
const byte display_number_of_digits = 4;
const byte display_digit_pins[] = { 7, 2, 4, A0 };
const byte display_segment_pins[] = { 6, 3, A2, A4, A5, 5, A1, A3 };
SevSeg sevseg;

/* Buzzer */
const int buzzer_pin = 13;

/* Heat element */
const float MIN_TEMPERATURE = 30.0;
const float MAX_TEMPERATURE = 120.0;
const int heat_element_pin = 11;

bool heater_state = false;
unsigned long last_heat_element_change = 0;


void buzz() {
  digitalWrite(buzzer_pin, HIGH);
  delay(50);
  digitalWrite(buzzer_pin, LOW);
}

void triple_buzz() {
  buzz();
  delay(50);
  buzz();
  delay(50);
  buzz();
}

void penta_buzz() {
  buzz();
  delay(150);
  buzz();
  delay(150);
  buzz();
  delay(150);
  buzz();
  delay(150);
  buzz();
}

bool get_heater() {
  return heater_state;
}

void heater(bool new_state) {
  if (heater_state && millis() - last_temperature_update > SENSOR_FAILURE_TIME) { // Heating must be stopped if temperature is not measured
    digitalWrite(heat_element_pin, LOW);
    heater_state = false;
    return;
  }
  if (new_state == heater_state) {
    return;
  }

  if (new_state) {
    digitalWrite(heat_element_pin, HIGH);
  } else {
    digitalWrite(heat_element_pin, LOW);
  }

  heater_state = new_state;
}

void display_error_code(int error_code) {
  char buf[5];
  snprintf(buf, sizeof(buf), "E%d", error_code);
  sevseg.setChars(buf);
}


void actuator_setup() {
  sevseg.begin(COMMON_ANODE, display_number_of_digits, display_digit_pins, display_segment_pins);

  pinMode(buzzer_pin, OUTPUT);
  pinMode(heat_element_pin, OUTPUT);
}

void actuator_loop() {
  sevseg.refreshDisplay();
  // sevseg.setBrightness(90);
}
