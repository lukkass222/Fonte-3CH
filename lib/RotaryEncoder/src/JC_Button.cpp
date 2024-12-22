// Arduino Button Library
// https://github.com/JChristensen/JC_Button
// Copyright (C) 2018 by Jack Christensen and licensed under
// GNU GPL v3.0, https://www.gnu.org/licenses/gpl.html
// #define _DEBUG_____
#include "JC_Button.h"
/*----------------------------------------------------------------------*
/ initialize a Button object and the pin it's connected to.             *
/-----------------------------------------------------------------------*/
JC_Button::JC_Button(uint8_t pin) : JC_Button(pin, INPUT_PULLUP)
{
}

JC_Button::JC_Button(uint8_t pin, uint8_t mode, uint32_t dbTime, uint8_t invert)
    : m_pin(pin), m_dbTime(dbTime), m_invert(invert)
{

    pinMode(m_pin, mode);
    m_state = digitalRead(m_pin);
    // m_invert = mode == INPUT_PULLUP;

    if (m_invert)
        m_state = !m_state;
    m_time = millis();
    m_lastState = m_state;
    m_changed = false;
    m_lastChange = m_time;

    /*
        //  Buzzer.begin(5);
        if (!loadData())
        {
            buzzerFreq = 523U;
            buzzerTime = 100U;
        }
        */
}

void JC_Button::readInterrupt()
{
    if (_updatedInterrupt == true)
        return;

    _readPin_interrupt = digitalRead(m_pin);
    _updatedInterrupt = true;
}

bool JC_Button::readUpdateLoop()
{
    if (_updatedInterrupt == true)
    {
        _updatedInterrupt = false;
    }
    else
    {
        _readPin_interrupt = digitalRead(m_pin);
    }

#ifdef _DEBUG_____
    Serial.print("read( ");
    Serial.print(m_pin);
    Serial.print(" ) interrupt is\t");
    Serial.print(_updatedInterrupt);
    Serial.print("\t|   read pin is\t");
    Serial.print(_readPin_interrupt);
#endif
    return read(_readPin_interrupt);
}

/*----------------------------------------------------------------------*
/ returns the state of the button, true if pressed, false if released.  *
/ does debouncing, captures and maintains times, previous state, etc.   *
/-----------------------------------------------------------------------*/
bool JC_Button::read(bool pinVal)
{
    /*
        if (lastUpdated == true)
        {
            lastUpdated = terrupts_Updated;
            Serial.print(" lastUpdated " );
            Serial.println(lastUpdated);
            return m_state;
        }
        else
        if (terrupts_Updated && m_state)
        {
            Serial.print(" terrupts_Updated && m_state " );
            Serial.print(terrupts_Updated);
            Serial.print(" && " );
            Serial.println(m_state);
            return m_state;
        }
        else if (terrupts_Updated)
        {
            Serial.print(" terrupts_Updated " );
            Serial.println(terrupts_Updated);

            lastUpdated = terrupts_Updated;
        }
    */

    uint32_t ms = millis();

    if (ms - m_lastChange < m_dbTime)
    {
        m_changed = false;
    }
    else
    {
        // bool pinVal = digitalRead(m_pin);
        if (m_invert)
            pinVal = !pinVal;

        m_lastState = m_state;
        m_state = pinVal;
        m_changed = (m_state != m_lastState);
        if (m_changed)
        {
            m_lastChange = ms;
            if (m_state)
            {
                // Buzzer.play(523, 100);
                //     tone(BUZZER_PIN, buzzerFreq, buzzerTime);
            }
        }
#ifdef _DEBUG_____
        Serial.print("\t|\t");

        Serial.print(m_state);
        Serial.print(" != ");
        Serial.println(m_lastState);
#endif
    }
    m_time = ms;

    return m_state;
}

/*----------------------------------------------------------------------*
 * isPressed() and isReleased() check the button state when it was last *
 * read, and return false (0) or true (!=0) accordingly.                *
 * These functions do not cause the button to be read.                  *
 *----------------------------------------------------------------------*/
bool JC_Button::isPressed()
{
    BUZZER(m_state);
    return m_state;
}

bool JC_Button::isReleased()
{
    BUZZER(!m_state);
    return !m_state;
}

/*----------------------------------------------------------------------*
 * wasPressed() and wasReleased() check the button state to see if it   *
 * changed between the last two reads and return false (0) or           *
 * true (!=0) accordingly.                                              *
 * These functions do not cause the button to be read.                  *
 *----------------------------------------------------------------------*/
bool JC_Button::wasPressed()
{
    BUZZER(m_state && m_changed);
    return m_state && m_changed;
}

bool JC_Button::wasReleased()
{
    BUZZER(!m_state && m_changed);
    return !m_state && m_changed;
}

/*----------------------------------------------------------------------*
 * pressedFor(ms) and releasedFor(ms) check to see if the button is     *
 * pressed (or released), and has been in that state for the specified  *
 * time in milliseconds. Returns false (0) or true (!=0) accordingly.   *
 * These functions do not cause the button to be read.                  *
 *----------------------------------------------------------------------*/
bool JC_Button::pressedFor(uint32_t ms)
{
    BUZZER(m_state && lastChange() >= ms);
    return m_state && lastChange() >= ms;
}

bool JC_Button::releasedFor(uint32_t ms)
{
    BUZZER(!m_state && lastChange() >= ms);
    return !m_state && lastChange() >= ms;
}

/*----------------------------------------------------------------------*
 * lastChange() returns the time the button last changed state,         *
 * in milliseconds.                                                     *
 *----------------------------------------------------------------------*/
uint32_t JC_Button::lastChange()
{
    return m_time - m_lastChange;
}

/*
void JC_Button::salveData()
{
    EEPROM.put(addres, buzzerFreq);
    addres += sizeof(int);
    EEPROM.put(addres, buzzerTime);
}

bool JC_Button::loadData()
{
    EEPROM.get(addres, buzzerTime);
    addres -= sizeof(int);
    EEPROM.get(addres, buzzerFreq);

    return buzzerTime != 0x00;
}

*/