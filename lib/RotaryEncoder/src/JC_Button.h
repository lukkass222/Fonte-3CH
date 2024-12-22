// Arduino Button Library
// https://github.com/JChristensen/JC_Button
// Copyright (C) 2018 by Jack Christensen and licensed under
// GNU GPL v3.0, https://www.gnu.org/licenses/gpl.html

#ifndef JC_BUTTON_H_INCLUDED
#define JC_BUTTON_H_INCLUDED

#include <Arduino.h>
#include <buzzer.h>

// #include <Tone.h>
typedef void (*CallbackBuzzer)(bool);

class JC_Button: virtual public buzzer
{
public:
    /// @brief  Button(pin, mode, dbTime, invert) instantiates a button object.
    //
    // Required parameter:
    /// @param pin      The Arduino pin the button is connected to
    //
    // Optional parameters:
    /// @param mode     INPUT_PULLUP to enable the AVR internal pullup resistor (default INPUT_PULLUP)
    /// @param dbTime   Debounce time in milliseconds (default 25ms)
    /// @param invert    true to interpret a low logic level as pressed (default true)
    JC_Button(uint8_t pin, uint8_t mode = INPUT_PULLUP, uint32_t dbTime =50, uint8_t invert = true);
    JC_Button(uint8_t pin);
    /*   Button(uint8_t pin, uint32_t dbTime=25, uint8_t puEnable=true, uint8_t invert=true)
           : m_pin(pin), m_dbTime(dbTime), m_puEnable(puEnable), m_invert(invert) {}
*/
    
    /// @brief Returns the current debounced button state, true for pressed,
    // false for released. Call this function frequently to ensure
    // the sketch is responsive to user input.
    bool readUpdateLoop();
    void readInterrupt();

    /// @brief Returns true if the button state was pressed at the last call to read().
    // Does not cause the button to be read.
    bool isPressed();

    /// @brief Returns true if the button state was released at the last call to read().
    // Does not cause the button to be read.
    bool isReleased();

    /// @brief Returns true if the button state at the last call to read() was pressed,
    // and this was a change since the previous read.
    bool wasPressed();

    /// @brief Returns true if the button state at the last call to read() was released,
    // and this was a change since the previous read.
    bool wasReleased();

    /// @brief Returns true if the button state at the last call to read() was pressed,
    // and has been in that state for at least the given number of milliseconds.
    bool pressedFor(uint32_t ms);

    /// @brief Returns true if the button state at the last call to read() was released,
    // and has been in that state for at least the given number of milliseconds.
    bool releasedFor(uint32_t ms);

    /// @brief Returns the time in milliseconds (from millis) that the button last
    // changed state.
    uint32_t lastChange();
/*
    byte addres = 0;
    void setBuzzerFreq(unsigned int frequency) { buzzerFreq = frequency; }
    void setBuzzerDuration(unsigned long duration) { buzzerTime = duration; }
    unsigned int getBuzzerFreq() { return buzzerFreq; }
    unsigned long getBuzzerDuration() { return buzzerTime; }
/*
    void salveData();
    bool loadData();
    // Tone Buzzer;
*/
private:

//CallbackBuzzer BUZZER;
bool _updatedInterrupt = false;
bool _readPin_interrupt;

    uint8_t m_pin;         // arduino pin number connected to button
    uint32_t m_dbTime;     // debounce time (ms)
                           //    bool m_puEnable;            // internal pullup resistor enabled
    bool m_invert;         // if true, interpret logic low as pressed, else interpret logic high as pressed
    bool m_state;          // current button state, true=pressed
    bool m_lastState;      // previous button state
    bool m_changed;        // state changed since last read
    uint32_t m_time;       // time of current state (ms from millis)
    uint32_t m_lastChange; // time of last state change (ms)

    bool read(bool pinVal);

protected:
/*
#define BUZZER_PIN 5
    unsigned int buzzerFreq;
    unsigned long buzzerTime;
*/

};

#ifndef WITHOUT_TOGGLEBUTTON
/// @brief a derived class for a "push-on, push-off" (toggle) type button.
// initial state can be given, default is off (false).
class ToggleButton : public JC_Button
{
public:
    /// @brief constructor is similar to Button, but includes the initial state for the toggle.
    //  ToggleButton(pin, mode, initialState, dbTime, invert) instantiates a ToggleButton object.
    //
    // Required parameter:
    /// @param pin      The Arduino pin the button is connected to
    //
    // Optional parameters:
    /// @param mode     INPUT_PULLUP to enable the AVR internal pullup resistor (default INPUT_PULLUP)
    /// @param initialState
    /// @param dbTime   Debounce time in milliseconds (default 25ms)
    /// @param invert    true to interpret a low logic level as pressed (default true)
    ToggleButton(uint8_t pin, uint8_t mode = INPUT_PULLUP, bool initialState = false, uint32_t dbTime = 25, uint8_t invert = true)
        : JC_Button(pin, mode, dbTime, invert), m_toggleState(initialState) {}

    // read the button and return its state.
    // should be called frequently.
    bool read()
    {
        JC_Button::readUpdateLoop();
        if (wasPressed())
        {
            m_toggleState = !m_toggleState;
            m_changed = true;
        }
        else
        {
            m_changed = false;
        }
        return m_toggleState;
    }

    // has the state changed?
    bool changed() { return m_changed; }

    // return the current state
    bool toggleState() { return m_toggleState; }

private:
    bool m_toggleState;
    bool m_changed;
};
#endif
#endif
