#ifndef compile
/*

PlatformIO IDE v2.3.3

-PINOS USADOS
--------------------------------------LCD----------------------------------------------
TFT_MOSI sda 13
TFT_SCLK scl 14
TFT_CS 25
TFT_MISO sda0 12  ;usado somente para o touch
TFT_DC 26    ;pode ser ligado ao vcc, porem desabilita os comando do display
TFT_RST 27   ;pode ser ligado ao vcc, porem desabilita os comando do display
TFT_BL 33

---------------------------------------ENCODER-----------------------------------------
pinSW 0 // BOTAO DO ENCODER
pinDT 4
pinCLK 16

----------------------------------BUTTON CHANNAL CHANGE------------------------------------
PIN 23
----------------------------------BUTTON ENABLE CHANGE------------------------------------
PIN 15
--------------------------------------PCA95---------------------------------------------
sda 21
scl 22

-------------------------------------BUZZER---------------------------------------------

PIN 19

*/
// #define CORE_DEBUG_LEVEL 4
#define USEDEBUG

// #include "esp_task_wdt.h"
#include <EEPROM.h>
#include <EncoderManager.h>
#include <managerMenu.h>
#include <channelHardwareControle.h>

// using namespace interface;

void task1(void *pvParameters)
{
  ChannelHardwareControle::setup();

  while (true)
  {
    ChannelHardwareControle::loop();

    //  esp_task_wdt_reset(); // Reseta o watchdog manualmente

    /*
        if (xSemaphoreTake(mutex, portMAX_DELAY)) {  // Tenta pegar o mutex
          xSemaphoreGive(mutex);                     // Libera o mutex
        }
        */
    xDelay(1); // Aguarda 0.001 ms

    // Verifica o espaço mínimo de pilha
    //  UBaseType_t highWaterMark = uxTaskGetStackHighWaterMark(NULL);
    //  Serial.print("Espaço livre de pilha (em palavras): ");
    //  Serial.println(highWaterMark);
  }
}

void setup()
{

  /*
    semaforo = xSemaphoreCreateBinary();
    xSemaphoreGive(semaforo); // Inicialize o semáforo com valor 1

    // Cria o mutex
    mutex = xSemaphoreCreateMutex();
    if (mutex == NULL)
    {
      Serial.println("Erro ao criar mutex");
      while (true)
        ; // Para o programa em caso de erro
    }
  */

  Serial.begin(9600);
  while (!Serial)
    ;
  PRINTLN("start");

  PRINT("EEPROM begin ");
  PRINTLN(EEPROM.begin(512));
  loadGlobalFlags();

  input::begin();
  Display::begin();

  xTaskCreate(task1, "Task 1", 15000, NULL, 1, NULL);

  delay(500);
}

void loop()
{

  Menu::menuLoop();

  input::loop();

  // delay(1000);
  /*
    for (size_t i = 0; i < 3; i++)
    {
      yesNoDialog.setSwapTo(tft,i);
   //   yesNoDialog.show(tft);

      delay(2000);
    }

    return;
    */

  /*
    for (size_t h = 0; h < 24; h++)
    {
      CH1.drawV_out(h);
      for (size_t m = 0; m < 60; m++)
      {
        CH1.drawI_out(m);
        for (size_t i = 0; i < 60; i++)
        {
          CH1.drawW_out(i);
          delay(1000);
        }
      }
    }
  */
}

#endif
