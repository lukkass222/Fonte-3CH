


#include <globalFlags.h>


#pragma once

#include "RotaryEncoder.h"
#include "JC_Button.h"

namespace input
{

#ifndef POWER_CHANNEL_PIN
#define POWER_CHANNEL_PIN 15
#endif
#ifndef CHANGE_CHANNEL_PIN
#define CHANGE_CHANNEL_PIN 23
#endif
#ifndef BUZZER_PIN
#define BUZZER_PIN 19
#endif
// DEFINIÇÕES DE PINOS DO ENCODER
#ifndef SW_PIN
#define SW_PIN 0 // BOTAO DO ENCODER
#endif
#ifndef DT_PIN
#define DT_PIN 4
#endif
#ifndef CLK_PIN
#define CLK_PIN 16
#endif

#define CLOCKWISE RotaryEncoder::Direction::CLOCKWISE               // gira sentido horario
#define COUNTERCLOCKWISE RotaryEncoder::Direction::COUNTERCLOCKWISE // gira sentido ant-horario
#define NOROTATION RotaryEncoder::Direction::NOROTATION
// lembra o ultimo giro
#define isLastCLOCKWISE Encoder.getLastDirection() == CLOCKWISE
#define isLastCOUNTERCLOCKWISE Encoder.getLastDirection() == COUNTERCLOCKWISE
#define isLastNOROTATION Encoder.getLastDirection() == NOROTATION
// verifica se esta girando
#define isCLOCKWISE input::Encoder.getActualDirection() == CLOCKWISE
#define isCOUNTERCLOCKWISE input::Encoder.getActualDirection() == COUNTERCLOCKWISE
#define isNOROTATION input::Encoder.getActualDirection() == NOROTATION

  class EncoderManager final : public JC_Button, public RotaryEncoder
  {
  public:
    EncoderManager(uint8_t _pinSW, uint8_t _pinDT, uint8_t _pinCLK);
    void Update_Loop();
    void Update_Interrupts();
    void begin();
  };

  EncoderManager::EncoderManager(uint8_t _pinSW, uint8_t _pinDT, uint8_t _pinCLK)
      : JC_Button(_pinSW, INPUT), RotaryEncoder(_pinDT, _pinCLK, INPUT)
  {
    setBuzzer(BUZZER_PIN);
  }

  void EncoderManager::Update_Loop()
  {
    this->RotaryUpdateLoop();
    this->readUpdateLoop();
  }

  void EncoderManager::Update_Interrupts()
  {
    this->tick();
    this->readInterrupt();
  }
  //--------------------------------INSTANCIA DO OBJETO--------------------------------------------------

  EncoderManager Encoder(SW_PIN, DT_PIN, CLK_PIN);

  JC_Button ChannelChange(CHANGE_CHANNEL_PIN, INPUT_PULLUP);
  JC_Button ChannelOnOffButton(POWER_CHANNEL_PIN, INPUT_PULLUP);
  //----------------------------------------------------------------------------------

  void begin()
  {

    Encoder.begin();
    ChannelChange.setBuzzer(BUZZER_PIN);
    ChannelOnOffButton.setBuzzer(BUZZER_PIN);

    Encoder.setBuzzer(currentGlobalFlags.duration, currentGlobalFlags.frequency);
    ChannelChange.setBuzzer(currentGlobalFlags.duration, currentGlobalFlags.frequency);
    ChannelOnOffButton.setBuzzer(currentGlobalFlags.duration, currentGlobalFlags.frequency);
  }

  void loop()
  {
    Encoder.Update_Loop();
    ChannelChange.readUpdateLoop();
    ChannelOnOffButton.readUpdateLoop();
  }

  void interrupt()
  {
    Encoder.Update_Interrupts();
    // Encoder.RotaryUpdateLoop();
  }

  void interrupt2()
  {
    ChannelChange.readInterrupt();
  }

  void EncoderManager::begin()
  {
    attachInterrupt(digitalPinToInterrupt(DT_PIN), interrupt, CHANGE);
    attachInterrupt(digitalPinToInterrupt(CLK_PIN), interrupt, CHANGE);
    attachInterrupt(digitalPinToInterrupt(SW_PIN), interrupt, CHANGE);

   // attachInterrupt(digitalPinToInterrupt(CHANGE_CHANNEL_PIN), interrupt2, CHANGE);

   // this->invertDirection();
  }

}