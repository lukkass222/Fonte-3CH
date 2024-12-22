// Arduino Button Library
// https://github.com/JChristensen/JC_Button
// Copyright (C) 2018 by Jack Christensen and licensed under
// GNU GPL v3.0, https://www.gnu.org/licenses/gpl.html
//
// Example sketch to turn an LED on and off with a tactile button switch.
// Wire the switch from the Arduino pin to ground.

#include <JC_Button.h> // https://github.com/JChristensen/JC_Button

// pin assignments
#define BUTTON_PIN 5 // connect a button switch from this pin to ground
#define LED_PIN 13   // the standard Arduino "pin 13" LED

JC_Button myBtn(BUTTON_PIN, INPUT_PULLUP, 100, true); // define the button

void setup()
{
    Serial.begin(9600);
    pinMode(LED_PIN, OUTPUT); // set the LED pin as an output
    PCICR |= (1 << PCIE2);    // HABILITA A INTERRUPÇÃO DAS PORTAS 0 A 7
    PCMSK2 |= (1 << PCINT21); // CONFIGURA AS PORTAS 5 PARA INTERRUPÇÃO
}

// The Interrupt Service Routine for Pin Change Interrupt 2
ISR(PCINT2_vect)
{
    myBtn.readInterrupt();
}

void loop()
{

    static bool ledState; // a variable that keeps the current LED status
    Serial.println("-------------------------------------------------------------------------------------");
    myBtn.read();         // read the button
 //delay(500);
    if (myBtn.wasReleased()) // if the button was released, change the LED state
    {
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState);
    }

    if (myBtn.wasPressed())     Serial.println("wasPressed");
    if (myBtn.wasReleased())    Serial.println("wasReleased");
    if (myBtn.isPressed())      Serial.println("isPressed");
    //if (myBtn.isReleased())     Serial.println("isReleased");
    //if (myBtn.pressedFor(500))  Serial.println("pressedFor");
    //if (myBtn.releasedFor(500)) Serial.println("releasedFor");
    //if (myBtn.lastChange())    {Serial.print("lastChange :"); Serial.println(myBtn.lastChange());}
    //delay(500);
    
}
