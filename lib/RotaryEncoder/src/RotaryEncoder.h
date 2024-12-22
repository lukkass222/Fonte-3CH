// -----
// RotaryEncoder.h - Library for using rotary encoders.
// This class is implemented for use with the Arduino environment.
// Copyright (c) by Matthias Hertel, http://www.mathertel.de
// This work is licensed under a BSD style license. See http://www.mathertel.de/License.aspx
// More information on: http://www.mathertel.de/Arduino
// -----
// 18.01.2014 created by Matthias Hertel
// 16.06.2019 pin initialization using INPUT_PULLUP
// -----

#ifndef RotaryEncoder_h
#define RotaryEncoder_h

#include "Arduino.h"
#include <buzzer.h>

// use FOUR3 mode when PIN_IN1, PIN_IN2 signals are always HIGH in latch position.
// encoder = new RotaryEncoder(PIN_IN1, PIN_IN2, RotaryEncoder::LatchMode::FOUR3);

// use FOUR0 mode when PIN_IN1, PIN_IN2 signals are always LOW in latch position.
// encoder = new RotaryEncoder(PIN_IN1, PIN_IN2, RotaryEncoder::LatchMode::FOUR0);

// use TWO03 mode when PIN_IN1, PIN_IN2 signals are both LOW or HIGH in latch position.

#define LATCH0 0 // input state at position 0
#define LATCH3 3 // input state at position 3

class RotaryEncoder: virtual public buzzer
{
public:
  enum Direction
  {
    NOROTATION = 0,
    CLOCKWISE = 1,
    COUNTERCLOCKWISE = -1
  };

  // ----- Constructor -----
  RotaryEncoder(int pin1, int pin2, uint8_t input_mode = INPUT_PULLUP);

  /// @brief redefine o encoder
  void reset();

  /// @brief inverte o sentido de rotação do encoder
  void invertDirection();

  // retrieve the current position
  long getPosition();

  /// @brief gera uma posição com aceleração em relaçao à quantidade e o tempo de giro
  /// @return retorna o valor da posição incrementado
  long getAcceleration(uint16_t ACCEL_INC = 84.03, uint16_t AccelerationCutoffMillis = 50, float linearAccel = -0.16);
  // long getAcceleration(uint8_t ENC_ACCEL_INC = 25, uint16_t TIME_ACCEL_INC = 150);

  // simple retrieve of the direction the knob was rotated at. 0 = No rotation, 1 = Clockwise, -1 = Counter Clockwise
  Direction getActualDirection();

  /// @brief
  /// @return reorna NOROTATION = 0 na primeira vez. depois varia entre CLOCKWISE = 1 ou COUNTERCLOCKWISE = -1
  Direction getLastDirection();

  // adjust the current position
  void setPosition(long newPosition);

  void setLimites(uint8_t min, uint8_t max);

  // call this function every some milliseconds or by using an interrupt for handling state changes of the rotary encoder.
  void tick(void);

  void RotaryUpdateLoop(void);
  // Returns the time in milliseconds between the current observed
  unsigned long getMillisBetweenRotations() const;

  // Returns the RPM
  unsigned long getRPM();

private:
  void updateDirection();

  int8_t m_min = -127;
  int8_t m_max = 127;
  uint_fast8_t _pinDT, _pinCLK; // Arduino pins used for the encoder.
  volatile int_fast8_t _oldState;
  int8_t _position;              // Internal position (4 times _positionExt)
  volatile int16_t _positionExt; // External position
  int16_t _positionExtPrev;      // External position (used only for direction checking)

  volatile unsigned long _positionExtTime;     // The time the last position change was detected.
  volatile unsigned long _positionExtTimePrev; // The time the previous position change was detected.
  Direction _direction;
  Direction _lastDirection;

public:
  bool _isInvertDirection;
};

#endif

// End