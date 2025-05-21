

#pragma once

#include "canvas/rect.h"
#include "TFT_eSPI_Ex.h" // Biblioteca do display TFT
#include "menu.h"
#include "setNumberDigit.h"
#include "EncoderManager.h"

#define GFXFF 0
#define GLCD 1
#define FONT1 GLCD
#define FONT2 2
#define FONT4 4
#define FONT6 6
#define FONT7 7
#define FONT8 8

#define TEXT_SMALL FONT1
#define TEXT_DIGITAL_FONTE FONT7
#define TEXT_BOLD &FreeMonoBold9pt7b

#define TFT_BACKGROUND TFT_BLACK
#define BACKGROUND_COLOR TFT_BACKGROUND      // Cor de fundo
#define CONTORNO_COLOR TFT_WHITE             // Cor de CONTORNO
#define CONTORNO_COLOR_CH_ON TFT_GREEN       // Cor de CONTORNO
#define CONTORNO_COLOR_CH_OFF CONTORNO_COLOR // Cor de CONTORNO

#define VOLTAGE_COLOR TFT_GREEN
#define TFT_I_OUT TFT_CYAN
#define TFT_W_OUT TFT_MAGENTA
#define TFT_INPUT _POWER TFT_PINK
#define TFT_SET_V_I TFT_YELLOW

// using CallbackFunc = bool (*)();

using CallbackFunc2 = CallbackFunc (*)();
static CallbackFunc2 TelaAtual = nullptr;
static CallbackFunc TelaSelecionada = nullptr;

TFT_eSPI_Ex display;

LcdGfxButton button_CH;
LcdGfxButton button_graphic_MODE;
LcdGfxButton button_C_MODE;
LcdGfxButton button_MEMORY;
LcdGfxButton button_CONFIG;

LcdGfxButton button_V_SET("V-SET");
LcdGfxButton button_I_SET("I-SET");

LcdGfxButton *m_ButtonArray[] = {
    &button_CH,
    &button_graphic_MODE,
    &button_C_MODE,
    &button_MEMORY,
    &button_CONFIG,

    &button_V_SET,
    &button_I_SET,
};

const NanoRect RECT_CH1 = {{0, 0}, {160, 320}};
const NanoRect RECT_CH2 = {{160, 0}, {320, 320}};
const NanoRect RECT_CH3 = {{320, 0}, {480, 320}};
uint8_t CHANNEL_SELECTED = 0;

SetNumberDigit<5> setNumberDigit;
LcdGfxMenu menu2;

const char *power_Titles[] = {
    "V",
    "I",
    "W",
};

const char *correntModesTitles[] = {
    "CV",
    "CC",
    "BAT",
};

const char *channel_On_Off_Titles[] = {
    "OFF",
    "ON",
};

const char *channel_use_graphic_Titles[] = {
    "D", // DIGITAL
    "G", // GRAFICO
};

namespace Display
{
//    TFT_eSPI_Ex tft = TFT_eSPI_Ex(); // Instancia o objeto TFT

    /// @brief Carrega as funçoes do Display. so deve ser chamado uma vez no inicio do programa.
    void begin()
    {
        display.init();         // Inicializa o display
        display.setRotation(1); // Define a orientação da tela para modo paisagem

        // Fundo preto
        display.fillScreen(BACKGROUND_COLOR);
        display.drawFastVLine(display.width() >> 1, 0, display.height(), TFT_WHITE);
       // spi_bus_free(VSPI_HOST);

       display.setFreeFont(TEXT_BOLD);
        setNumberDigit.updateSize(display); // valida o NumberDigit
    }
}

//#define display Display::tft

void moveMenu()
{
    if (isCLOCKWISE)
    {
        menu2.up();
        menu2.show(display);
    }
    else if (isCOUNTERCLOCKWISE)
    {
        menu2.down();
        menu2.show(display);
    }
}

void moveMenu(int16_t pos)
{
    if (!isNOROTATION)
    {
        menu2.setButtonsSelection(pos);
        menu2.show(display);
    }
}