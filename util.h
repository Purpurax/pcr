#ifndef UTIL_H
#define UTIL_H

enum Mode {
  NOTHING,
  PCR,
  INCUBATOR,
  LEARNING
};

Mode current_mode = Mode::NOTHING;
int mode_state = 0;
float target_temperature = 0.0;
// int seed;

#endif
