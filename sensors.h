#ifndef SENSORS_H
#define SENSORS_H

#include <ezButton.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#include "serial.h"


/* Rotary Encoder (3.3V) */
const int clock_pin = 8;
const int data_pin = 9;
const int button_pin = 10;
const int ROTATION_SENSITIVITY = 3;

int clock_state;
int prev_clock_state;

ezButton button(button_pin);
int rotation_steps = 0;
bool button_pressed = false;

/* Temperature sensor */
OneWire oneWire(12);
DallasTemperature temperature_sensor(&oneWire);

const unsigned long TEMP_CONVERSION_TIME = 750;
const unsigned long TEMP_UPDATE_TIME = 1000;
const float SENSOR_FAILURE_TIME = 10000;

bool temperature_conversion_requested = false;
unsigned long temperature_request_time = 0;
float previous_temperature = 0.0;
float current_temperature = 0.0;
unsigned long last_temperature_update = 0;

void check_for_rotary_encoder_rotation() {
  clock_state = digitalRead(clock_pin);

  if (clock_state != prev_clock_state && clock_state == HIGH) {
    if (digitalRead(data_pin) == HIGH) {
      rotation_steps--;
    } else {
      rotation_steps++;
    }
  }

  prev_clock_state = clock_state;
}

void check_for_button_press() {
  button.loop();
  button_pressed = button.isPressed();
}

void check_for_temperature() {
  if (millis() - last_temperature_update >= SENSOR_FAILURE_TIME) {
    current_temperature = 0.0;
    previous_temperature = 0.0;
  }

  if (!temperature_conversion_requested
      && millis() - last_temperature_update >= TEMP_UPDATE_TIME) {
    temperature_sensor.requestTemperatures();
    temperature_conversion_requested = true;
    temperature_request_time = millis();
    return;
  }

  if (temperature_conversion_requested
      && millis() - temperature_request_time >= TEMP_CONVERSION_TIME) {
    float t = temperature_sensor.getTempCByIndex(0);

    if (t != DEVICE_DISCONNECTED_C) {
      if (current_temperature != t) {
        previous_temperature = current_temperature;
      }
      current_temperature = t;
    }

    temperature_conversion_requested = false;
    last_temperature_update = millis();
  }
}

void check_sensors() {
  check_for_rotary_encoder_rotation();
  check_for_temperature();
  check_for_serial();
  check_for_button_press();
}

void sensor_setup() {
  pinMode(clock_pin, INPUT);
  pinMode(data_pin, INPUT);
  button.setDebounceTime(90);
  prev_clock_state = digitalRead(clock_pin);

  temperature_sensor.begin();
  temperature_sensor.setWaitForConversion(false);  // non-blocking
}

#endif
