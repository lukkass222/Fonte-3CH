#ifdef compile

#include <lcdgfx.h> // Biblioteca lcdgfx para displays
#include "lcdgfx_gui.h"

#define TFT_MISO -1 // Automatically assigned
#define TFT_MOSI -1 // Automatically assigned
#define TFT_SCLK -1 // Automatically assigned

#define TFT_CS SS // Chip select control pin D8
#define TFT_DC 16 // Data Command control pin
#define TFT_RST 17
#define TFT_BL 2

// Definir o display com o driver ST7789
DisplayST7789_240x320x16_SPI display(TFT_RST, {-1, TFT_CS, TFT_DC, 60000000, TFT_SCLK, TFT_MOSI});

// Definir as cores conforme a imagem
#define COLOR_GREEN RGB_COLOR16(0, 255, 0)
#define COLOR_CYAN RGB_COLOR16(0, 255, 255)
#define COLOR_MAGENTA RGB_COLOR16(255, 0, 255)
#define COLOR_YELLOW RGB_COLOR16(255, 255, 0)
#define COLOR_WHITE RGB_COLOR16(255, 255, 255)
#define COLOR_GRAY RGB_COLOR16(150, 147, 147)
#define COLOR_BLACK RGB_COLOR16(0, 0, 0)

void setup()
{
    lcd_gpioMode(TFT_BL, LCD_GPIO_OUTPUT);
    lcd_gpioWrite(TFT_BL, LCD_HIGH);

    // Inicializar o display
    display.begin();
    display.setFixedFont(ssd1306xled_font6x8);
    display.getInterface().setRotation(1); // Rotação para modo paisagem
    display.clear();                       // Limpar a tela
}

void loop()
{
    // Pode-se atualizar os valores dinamicamente, se desejado

    delay(1000);
    // Renderizar os elementos da interface

    // Título superior com data e temperatura
    display.setColor(COLOR_WHITE);
    display.setFixedFont(ssd1306xled_font6x8); // Fonte fixa, tamanho pequeno
    display.printFixed(5, 5, "04-11-2021 06:10:04   30°C");

    // Valores grandes (0.000V, 0.000A, 0.000W)
    display.setColor(COLOR_GREEN);
    display.setFixedFont(ssd1306xled_font8x16); // Fonte grande para valores
    display.printFixedN(10, 30, "0.000V", STYLE_BOLD, FONT_SIZE_2X);

    display.setColor(COLOR_CYAN);
    display.printFixedN(10, 75, "0.000A", STYLE_BOLD, FONT_SIZE_2X);

    display.setColor(COLOR_MAGENTA);
    display.printFixedN(10, 120, "0.000W", STYLE_BOLD, FONT_SIZE_2X);

    // Caixa de dados à direita (INPUT, V-SET, etc)
    display.setFixedFont(ssd1306xled_font6x8); // Volta para a fonte pequena
    display.setColor(COLOR_MAGENTA);
    display.printFixed(105, 30, "INPUT");
    display.printFixed(130, 30, "61.01V");

    display.setColor(COLOR_YELLOW);
    display.printFixed(105, 65, "V-SET");
    display.printFixed(130, 65, "5.000V");

    display.printFixed(105, 100, "I-SET");
    display.printFixed(130, 100, "0.190A");

    display.setColor(COLOR_CYAN);
    display.printFixed(110, 135, "OVP");
    display.printFixed(130, 135, "62.00V");

    display.printFixed(110, 170, "OCP");
    display.printFixed(130, 170, "18.20A");

    // OPP e OFF na parte inferior
    display.setColor(COLOR_GRAY);
    display.printFixed(105, 205, "OPP");
    display.printFixed(140, 205, "OFF");

    // Parte inferior com M0, CV e outros botões
    display.setFixedFont(ssd1306xled_font8x16); // Fonte média para os botões
    display.setColor(COLOR_WHITE);
    display.printFixed(10, 180, "M0");
    display.printFixed(45, 180, "CV");

    // Pequena barra embaixo dos botões para destacar
    display.setColor(COLOR_WHITE);
    display.drawLine(5, 175, 90, 175); // Retângulo ao redor
}

#endif