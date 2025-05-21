
#include <interfaceFlags.h>

#pragma once

typedef struct
{
    NanoPoint BUTTON_CHANNEL_NAME;
    NanoPoint BUTTON_USE_GRAPHIC;
    NanoPoint BUTTON_CURRENT_MODE;
    NanoPoint BUTTON_MEMORY;
    NanoPoint BUTTON_CONFIG;

    NanoPoint out_V;
    NanoPoint out_A;
    NanoPoint out_W;
    
    /// DESCONTINUADO
    NanoPoint in_I;
    /// DESCONTINUADO
    NanoPoint in_W;
    /// DESCONTINUADO
    NanoPoint convertFator;

    NanoPoint mah;
    NanoPoint mwh;

    NanoRect BUTTON_SET_V;
    NanoRect BUTTON_SET_A;

    NanoPoint NUMBER_DIGIT_V;
    NanoPoint NUMBER_DIGIT_A;

} interfacePositions;

class baseChannel
{

public:
    DisplayValues inputValues;
    DisplayValues outputValues;
    channelFlags m_channellFlags; // ajustes de volt e current maximas

    /**
     * carrega os ajustes personalizados do canal
     */
    void loadEeprom(uint_fast8_t channel_index) //n esta sendo usado. usando a no HardwareControle.h
    {
        EEPROM.get(GET_ADDR_CHANNEL_MEMORY(channel_index), m_channellFlags);

        if (m_channellFlags.isLoad != 1)
        {
            m_channellFlags = channelFlags();
        }
    }

protected:
    interfacePositions positions;
    const static uint8_t _borda = 5;
    const static uint8_t _space = 5;

    // Função para desenhar uma area com texto no centro
    NanoPoint drawRect(const char *text, NanoRect rect, uint32_t color, uint32_t bgColor, uint32_t contornoColor = CONTORNO_COLOR)
    {
        const uint8_t space = 8;
        if (!rect.p2.x)
        {
            const lcduint_t width = display.textWidth(text);
            rect.p2.x = rect.p1.x + width - 1 + space;
        }

        if (!rect.p2.y)
        {
            const lcduint_t height = display.fontHeight();
            rect.p2.y = rect.p1.y + height - 1 + space;
        }

        display.setTextColor(color, bgColor); // Define a cor do texto (preto sobre o fundo do botão)
        display.fillRect(rect, bgColor);
        display.drawRect(rect, contornoColor);

        const uint16_t width = rect.width();
        const uint16_t height = rect.height();

        //    uint_fast8_t centerx = rect.x + (width - display.textWidth(text)) / 2;
        //    uint_fast8_t centery = rect.y + (height - display.fontHeight()) / 2;
        display.setTextDatum(CC_DATUM);
        display.drawString(text, rect.p1.x + (width >> 1), rect.p1.y + (height >> 1)); // Posiciona o texto dentro do botão
        display.setTextDatum(0);
        display.setCursor(rect.p1.x + width, rect.p1.y + height);

        return {width, height};
    }

    void drawOutput(float value, const char *label, const NanoPoint &pos, const uint16_t &color, const int16_t &font = TEXT_DIGITAL_FONTE)
    {
        display.setTextSize(1); // Ajustar o tamanho do texto para caber na tela
        const uint8_t _button_cursor = pos.y + display.fontHeight(font);
        // posição final da tela grande

        display.setTextColor(color, BACKGROUND_COLOR);
        display.setCursor(pos.x, pos.y, font);

        if (value <= 9.999)
            display.print(value, 3); // Valor grande para a tensão
        else if (value <= 99.999)
            display.print(value, 2); // Valor grande para a tensão
        else
            display.print(value, 1); // Valor grande para a tensão

        display.setTextSize(2);
        display.setCursor(display.getCursorX() - 1, _button_cursor - display.fontHeight(TEXT_SMALL), TEXT_SMALL);
        display.print(label); // Letra "V" menor para volts
        display.setCursor(display.getCursorX(), _button_cursor);
    }

    void drawInput(const char *title, float value, const char *label, const NanoPoint &pos, const uint16_t &color)
    {
        lcdint_t xpos = pos.x;
        lcdint_t ypos = pos.y;

        display.setTextSize(1);

        if (!display.isFreeFont())
            display.setFreeFont(TEXT_BOLD);

        // xpos += _space + drawRect(title, pos, TFT_BLACK, TFT_PINK).x;

        display.setTextColor(color, TFT_BACKGROUND);

        if (value <= 9.999)
            display.drawFloat(value, 3, xpos, ypos);
        else if (value <= 99.999)
            display.drawFloat(value, 2, xpos, ypos);
        else
            display.drawFloat(value, 1, xpos, ypos);

        display.drawString(label, display.textWidth("000.0") + xpos, ypos); // desenha o V no final
        display.setCursor(display.textWidth("000.0V") + xpos, ypos + display.fontHeight());
    }

private:
};