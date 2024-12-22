// -----
// RotaryEncoder.cpp - Library for using rotary encoders.
// This class is implemented for use with the Arduino environment.
// Copyright (c) by Matthias Hertel, http://www.mathertel.de
// This work is licensed under a BSD style license. See http://www.mathertel.de/License.aspx
// More information on: http://www.mathertel.de/Arduino
// -----
// 18.01.2014 created by Matthias Hertel
// 17.06.2015 minor updates.
// -----

#include "RotaryEncoder.h"

// https://www.robocore.net/tutoriais/leitura-encoder-e2q2
//  The array holds the values �1 for the entries where a position was decremented,
//  a 1 for the entries where the position was incremented
//  and 0 in all the other (no change or not valid) cases.

const int8_t KNOBDIR[] = {
    0, -1, 1, 0,
    1, 0, 0, -1,
    -1, 0, 0, 1,
    0, 1, -1, 0};

// positions: [3] 1 0 2 [3] 1 0 2 [3]
// [3] is the positions where my rotary switch detends
// ==> right, count up
// <== left,  count down

// ----- Initialization and Default Values -----
// INPUT_PULLUP is Default
RotaryEncoder::RotaryEncoder(int pin_dt, int pin_clk, uint8_t input_mode)
{

  // Remember Hardware Setup
  _pinDT = pin_dt;
  _pinCLK = pin_clk;

  // Setup the input pins and turn on pullup resistor
  pinMode(pin_dt, input_mode);
  pinMode(pin_clk, input_mode);

  // when not started in motion, the current state of the encoder should be 3
  _oldState = 3;

  // start with position 0;
  _position = 0;
  _positionExt = 0;
  _positionExtPrev = 0;
  _lastDirection = Direction::NOROTATION;
  _isInvertDirection = 0;

} // RotaryEncoder()

void RotaryEncoder::reset()
{

  _oldState = 3;

  // start with position 0;
  _position = 0;
  _positionExt = 0;
  _positionExtPrev = 0;
  _lastDirection = Direction::NOROTATION;
}

void RotaryEncoder::invertDirection()
{
  uint8_t newPinDt = _pinDT;
  _pinDT = _pinCLK;
  _pinCLK = newPinDt;

  _isInvertDirection = !_isInvertDirection;
}

RotaryEncoder::Direction RotaryEncoder::getLastDirection()
{
  return _lastDirection;

} // getlastDirection()

RotaryEncoder::Direction RotaryEncoder::getActualDirection()
{
  return _direction;
}

long RotaryEncoder::getPosition()
{
  return _positionExt;
} // getPosition()

void RotaryEncoder::setPosition(long newPosition)
{
  if (newPosition > m_max)
    newPosition = m_max;
  if (newPosition < m_min)
    newPosition = m_min;
  // only adjust the external part of the position.
  //  _position = ((newPosition << 2) | (_position & 0x03L));
  _positionExt = newPosition;
  _positionExtPrev = newPosition;
} // setPosition()

void RotaryEncoder::setLimites(uint8_t min, uint8_t max)
{
  m_min = min;
  m_max = max;
}

unsigned long RotaryEncoder::getMillisBetweenRotations() const
{
  return _positionExtTime - _positionExtTimePrev;
}

void RotaryEncoder::RotaryUpdateLoop(void)
{
  updateDirection();
  //  interrupts();
}

int old_sig1, old_sig2;
void RotaryEncoder::tick(void)
{
  int sig1 = digitalRead(_pinDT);
  int sig2 = digitalRead(_pinCLK);
  /*
    if (sig2 == sig1)
    {
      if (old_sig1 == old_sig2)
      {
        _positionExt -= 1;
      }
    }
  else
    if (sig2 != sig1)
    {
      if (old_sig1 != old_sig2)
      {
        _positionExt += 1;
      }
    }
        old_sig1 = sig1;
        old_sig2 = sig2;
        _positionExtTimePrev = _positionExtTime;
        _positionExtTime = millis();

  return;
  */
  int8_t thisState = sig1 | (sig2 << 1);

  if (_oldState != thisState)
  {
    _position += KNOBDIR[thisState | (_oldState << 2)];
    _oldState = thisState;

    if ((thisState == LATCH3))
    {
      // The hardware has 4 steps with a latch on the input state 3
      _positionExt += _position >> 2;

      if (_positionExt > m_max)
      {
        _positionExt = m_min;
        _positionExtPrev = _positionExt - 1;
      }
      else if (_positionExt < m_min)
      {
        _positionExt = m_max;
        _positionExtPrev = _positionExt + 1;
      }

      _position = 0;
      _positionExtTimePrev = _positionExtTime;
      _positionExtTime = millis();
    }

  } // if

  // updateDirection();

} // tick()

void RotaryEncoder::updateDirection()
{
  _direction = Direction::NOROTATION;

  if (_positionExtPrev > _positionExt)
  {
    _lastDirection = _direction = Direction::COUNTERCLOCKWISE;
    BUZZER(1);
  }
  else if (_positionExtPrev < _positionExt)
  {
    _lastDirection = _direction = Direction::CLOCKWISE;
    BUZZER(1);
  }

  _positionExtPrev = _positionExt;
}

// at 4ms, we want to have maximum acceleration
#define kAccelerationShortCutffMillis 4
// linear acceleration: incline
#define m -0.16

long RotaryEncoder::getAcceleration(uint16_t ACCEL_INC, uint16_t AccelerationCutoffMillis, float linearAccel)
{

  long tick = 1;

  if (_direction != RotaryEncoder::Direction::NOROTATION)
  {
    // ... but only of the direction of rotation matched and there
    // actually was a previous rotation.

    unsigned long timeToLastPosition = millis() - _positionExtTime;
    unsigned long deltat = max(getMillisBetweenRotations(), timeToLastPosition);

    if ((uint16_t)deltat < AccelerationCutoffMillis)
    {
      /*
      if (deltat < kAccelerationShortCutffMillis)
      {
        // limit to maximum acceleration
        deltat = kAccelerationShortCutffMillis;
      }

      float ticksActual_float = linearAccel * deltat + ACCEL_INC;
      */

      float ticksActual_float = deltat * 100 / AccelerationCutoffMillis;
      ticksActual_float = 100 - ticksActual_float;

      // Round by adding 1
      // Then again remove 1 to determine the actual delta to the encoder
      // value, as the encoder already ticked by 1 tick in the correct
      // direction. Thus, just cast to an integer type.
      long deltaTicks = (long)ticksActual_float;
      /*
      if (deltaTicks < 1)
        deltaTicks = 1;
*/
      deltaTicks *= ACCEL_INC;
      /*
            // Adjust sign: Needs to be inverted for counterclockwise operation
            if (_direction == RotaryEncoder::Direction::COUNTERCLOCKWISE)
            {
              deltaTicks = -(deltaTicks);
            }
      */
      (tick += deltaTicks);

      Serial.print("deltat -- ");
      Serial.print(deltat);
      Serial.print(" +++ ");

      Serial.print("ticksActual_float -- ");
      Serial.print(ticksActual_float);
      Serial.print(" +++ ");

      Serial.print("deltaTicks -- ");
      Serial.print(deltaTicks);
      Serial.print(" +++ ");
    }

    Serial.print("getMillisBetweenRotations -- ");
    Serial.print(getMillisBetweenRotations());
    Serial.print(" +++ ");
    Serial.println();
  }

  return tick;

} // getAcceleration()

unsigned long RotaryEncoder::getRPM()
{
  // calculate max of difference in time between last position changes or last change and now.
  unsigned long timeBetweenLastPositions = _positionExtTime - _positionExtTimePrev;
  unsigned long timeToLastPosition = millis() - _positionExtTime;
  unsigned long t = max(timeBetweenLastPositions, timeToLastPosition);
  return 60000.0 / ((float)(t * 20));
}
// End