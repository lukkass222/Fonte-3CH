

#pragma once

#ifndef BUZZER_INCLUDED
#define BUZZER_INCLUDED

#include <Arduino.h>
#include <SPI.h>
class buzzer
{

public:
  int buzzerPin = -1; // Pino do ESP32 conectado ao buzzer
  int frequency = 5000;
  int duration = 50;

  virtual void setBuzzer(const int8_t pin = -1)
  {
    buzzerPin = pin;
  }

  virtual void setBuzzer(int &duraction, int &frequencia)
  {
    duration = duraction;
    frequency = frequencia;
  }

  virtual void BUZZER(bool v)
  {
    if (!v)
      return;

    if (buzzerPin == -1)
      return;

    noTone(buzzerPin);
    // Gera o tom no pino do buzzer
    tone(buzzerPin, frequency, duration);

    // Aguarda a duração do som para evitar sobreposição
    // delay(duration);
    // Para de gerar o som
  }
};

#endif