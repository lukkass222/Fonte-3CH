
// #include <interfaceFlags.h> // Biblioteca do display TFT
#include <globalFlags.h>

#include <graphics.h>
// #include <baseChannel.h>

#include "./TELAS/setNumberSettings.h"
#include "./TELAS/correntModoSettings.h"
#include "./TELAS/memorySettings.h"

#pragma once

class drawCH : public baseChannel
{
public:
    drawCH(const char *name, uint_fast8_t channelIndex, const NanoRect &rect = {}) // : graphic(150+1)
    {
        outputValues = DisplayValues();
        inputValues = DisplayValues();
        m_channelName = name;
        m_rect = rect;
    }

    NanoPoint drawChannelName()
    {
        display.setFreeFont(TEXT_BOLD);

        int16_t color = CONTORNO_COLOR_CH_OFF;
        int16_t Bgcolor = TFT_BLUE;

        if (isPower())
        {
            color = TFT_BLUE;
            Bgcolor = CONTORNO_COLOR_CH_ON;
        }
        else if (m_focus)
        {
            color = TFT_BLUE;
            Bgcolor = CONTORNO_COLOR_CH_OFF;
        }

        return drawRect(m_channelName, {{m_rect.p1}, {m_rect.p2.x, 0}}, color, Bgcolor);
    }

    NanoPoint drawButtonPower()
    {
        return drawButton(channel_On_Off_Titles[m_onOffStatus], &button_CH, {positions.BUTTON_CHANNEL_NAME}, TFT_WHITE, TFT_BLUE);
    }

    NanoPoint drawButtonGraphicMode()
    {
        return drawButton((channel_use_graphic_Titles[m_useGraficMode]), &button_graphic_MODE, {positions.BUTTON_USE_GRAPHIC}, TFT_WHITE, TFT_BLUE);
    }

    NanoPoint drawButtonMODE()
    {
        m_old_CC_mode = (uint8_t)m_memoryFlags.CorrentMode;
        return drawButton(correntModesTitles[m_old_CC_mode], &button_C_MODE, {positions.BUTTON_CURRENT_MODE}, TFT_WHITE, m_old_CC_mode == CORENT_MODE::CC ? TFT_RED : TFT_BLUE);
    }

    NanoPoint drawButtonMemory()
    {
        return drawButton("M0", &button_MEMORY, {positions.BUTTON_MEMORY}, TFT_WHITE, TFT_BLUE);
    }

    NanoPoint drawButtonConfig()
    {
        return drawButton("CF", &button_CONFIG, {positions.BUTTON_CONFIG}, TFT_WHITE, TFT_BLUE);
    }

    void drawV_out(float value)
    {
        if (value == outputValues.getVoltage())
            return;
        outputValues.setVoltage(value);
        drawOutput(value, power_Titles[0], positions.out_V, TFT_GREEN, FONT7);
    }

    void drawI_out(float value)
    {
        if (value == outputValues.getCurrent())
            return;
        outputValues.setCurrent(value);
        drawOutput(value, power_Titles[1], positions.out_A, TFT_CYAN, FONT7);
    }

    void drawV_out()
    {
        if (oldOutVolt == outputValues.getVoltage())
            return;
        oldOutVolt = outputValues.getVoltage();
        drawOutput(oldOutVolt, power_Titles[0], positions.out_V, VOLTAGE_COLOR, FONT7);
    }

    void drawI_out()
    {
        if (oldOutAmpere == outputValues.getCurrent())
            return;
        oldOutAmpere = outputValues.getCurrent();
        drawOutput(oldOutAmpere, power_Titles[1], positions.out_A, TFT_CYAN, FONT7);
    }

    void drawW_out()
    {
        if (oldOutWatts == outputValues.getWatts())
            return;
        oldOutWatts = outputValues.getWatts();
        drawOutput(oldOutWatts, power_Titles[2], positions.out_W, TFT_MAGENTA, FONT7);
    }

    void drawMah_out()
    {
        if (m_old_mah == outputValues.getMah())
            return;

        m_old_mah = outputValues.getMah();
        drawInput("", m_old_mah, " mah", positions.mah, TFT_PINK);
    }

    void drawMwh_out()
    {
        if (m_old_mwh == outputValues.getMwh())
            return;

        m_old_mwh = outputValues.getMwh();
        drawInput("", m_old_mwh, " mwh", positions.mwh, TFT_PINK);
    }

    /// @brief descontinuado
    ///@TODO
    void drawI_in()
    {
        return;
        if (oldInAmpere == inputValues.getCurrent())
            return;
        oldInAmpere = inputValues.getCurrent();
        drawInput("IN", oldInAmpere, power_Titles[1], positions.in_I, TFT_PINK);
    }
    /// @brief descontinuado
    ///@TODO
    void drawW_in()
    {
        return;
        if (oldInWatts == inputValues.getWatts())
            return;
        oldInWatts = inputValues.getWatts();
        drawInput("IN", oldInWatts, power_Titles[2], positions.in_W, TFT_PINK);
    }

    /// @brief descontinuado
    ///@TODO
    void drawFator()
    {
        if (oldInWatts == inputValues.getWatts())
            if (oldOutWatts == outputValues.getWatts())
                return;

        float w = inputValues.getWatts();
        if (w < 00.001)
            w += 0.001;

        drawFator(outputValues.getWatts() / w);
    }
    /// @brief descontinuado
    ///@TODO
    void drawFator(float value)
    {
        return;
        drawInput("", value, "%", positions.convertFator, TFT_PINK);
    }

    void setPowerStatus(bool onOff)
    {
        m_onOffStatus = onOff;
    }

    bool isPower()
    {
        return m_onOffStatus;
    }

    void setFocus(bool focus)
    {
        m_focus = focus;
        drawInterface();
    }

    bool isActive()
    {
        return m_focus;
    }
    /// @brief habilita ou desativa o grafico
    /// @param mode 1 habilita, 2 desativa o grafico
    void setGraficMode(bool mode)
    {
        m_useGraficMode = mode;

        if (!mode)
        {
            display.fillRect(TelaGrafica.graphicRect, BACKGROUND_COLOR);
        }
    }

    bool isGraphicMode()
    {
        return m_useGraficMode;
    }
    /// Recturns rectangle area of the button
    const NanoRect &getRect() const
    {
        return m_rect;
    }

    SetNumberDigit<5> *getSettingIset()
    {
        setNumberDigit.setRect({positions.NUMBER_DIGIT_A});
        setNumberDigit.setTextSize(display, 1);
        setNumberDigit.setMaxNumber(MAX_CURRENT);
        setNumberDigit.setNumero(&m_memoryFlags.DEFINED_CC);
        return &setNumberDigit;
    }

    SetNumberDigit<5> *getSettingVset()
    {
        setNumberDigit.setRect({positions.NUMBER_DIGIT_V});
        setNumberDigit.setTextSize(display, 1);
        setNumberDigit.setMaxNumber(MAX_VOLTAGE);
        setNumberDigit.setNumero(&m_memoryFlags.DEFINED_CV);
        return &setNumberDigit;
    }

    void checkPowerLimit()
    {
        if ((m_memoryFlags.DEFINED_CV * m_memoryFlags.DEFINED_CC) > MAX_WATTS) // limita pela potencia
        {
            m_memoryFlags.DEFINED_CC = MAX_WATTS / m_memoryFlags.DEFINED_CV;
        }
    }

    const float PORCENT = 0.1; // 10%
    /// verifica se esta em modo cc ou cv
    void checkCCMode()
    {
        if (m_memoryFlags.CorrentMode == CORENT_MODE::BAT)
            return;

        float dezporcent = m_memoryFlags.DEFINED_CC * PORCENT; // 10% da corrente
        if (outputValues.getCurrent() >= m_memoryFlags.DEFINED_CC - dezporcent)
        {
            dezporcent = m_memoryFlags.DEFINED_CV * PORCENT;
            if (outputValues.getVoltage() < m_memoryFlags.DEFINED_CV - dezporcent)
            {
                m_memoryFlags.CorrentMode = CORENT_MODE::CC;
            }
        }
        else
        {
            m_memoryFlags.CorrentMode = CORENT_MODE::CV;
        }

        if ((CORENT_MODE)m_old_CC_mode == m_memoryFlags.CorrentMode) // atualiza o botão somente se ouver mudança
            return;

        drawButtonMODE();
    }

private:
    NanoPoint drawButton(const char *title, LcdGfxButton *button_set, NanoRect rect, const uint16_t color = TFT_YELLOW, const uint16_t bgColor = TFT_BLACK)
    {
        display.setTextFont(TEXT_SMALL);

        /* o botao ficaria com as informações do ultimo canal desenhado, pra evitar q o botão do foco tenha
        informaçoes de outro canal usamos um temporario.
        */
        if (m_focus)
        {
            button_set->setTitle(title);
            button_set->setRect(rect);
            //  button_set->setFocus(false);
        }
        else
        {
            LcdGfxButton _button_set(title, {rect}); // APENAS CRIA UM BOTÃO TEMPORARIO NOS CANAIS NAO SELECIONADOS
            button_set = &_button_set;
        }

        button_set->setColor(color, bgColor);
        // button_set->setFocus(false);
        button_set->show(display);

        rect.p1 += button_set->getSize();
        display.setCursor(rect.p1.x, rect.p1.y);

        return button_set->getSize();
    }

    NanoPoint drawSetDigit(const char *title, LcdGfxButton *button_set, const float &oldValue, const NanoRect &rect, NanoPoint &pos)
    {
        drawButton(title, button_set, rect);
        pos = {rect.p1.x, display.getCursorY() - 1};
        return drawSetDigit(oldValue, pos);
    }

    static NanoPoint drawSetDigit(const float &oldValue, NanoPoint pos)
    {
        display.setFreeFont(TEXT_BOLD);

        setNumberDigit.setTextColor(TFT_YELLOW, TFT_BLACK);
        setNumberDigit.setTextSelectColor(TFT_RED, TFT_BLACK);

        setNumberDigit.setRect({pos});
        setNumberDigit.setTextSize(display, 1);
        setNumberDigit.setNumero(oldValue);

        setNumberDigit.show(display);

        pos += setNumberDigit.getSize();
        display.setCursor(pos.x, pos.y);

        return setNumberDigit.getSize();
    }

    // Função para desenhar a interface ajustada para a tela de 320x480 em modo paisagem
    void drawInterface()
    {
        display.setTextSize(1);

        oldOutVolt = oldOutAmpere = oldOutWatts = m_old_mah = oldInAmpere = oldInWatts = m_old_mwh = -1;

        // dimensiona os botoes
        const uint8_t count = 5; // numero de botoes
        NanoPoint size[count];

        size[0] = drawButtonPower();
        size[1] = size[0] + drawButtonGraphicMode();
        size[2] = size[1] + drawButtonMODE();
        size[3] = size[2] + drawButtonMemory();
        size[4] = size[3] + drawButtonConfig();

        //        setNumberDigit.setRect(positions.BUTTON_SET_V);
        //        setNumberDigit.updateSize(display);
        const uint8_t space = ((m_rect.width() - _borda * 2) - size[count - 1].x) / (count + 1); // dimensiona os botoes

        display.fillRect(m_rect, TFT_BACKGROUND);

        //  display.drawRect(m_rect, 1, CONTORNO_COLOR);

        int_fast16_t ypos = drawChannelName().y;
        ypos += m_rect.p1.y + _space;

        if (m_focus)
        {
            currentMemoryflags = &m_memoryFlags;
            currentChannelflags = &m_channellFlags;
            currentOutputValues = &outputValues;
            currentinputValues = &inputValues;
            CH_ON = &m_onOffStatus;

            if (isPower())
                display.drawRect(m_rect, _borda, CONTORNO_COLOR_CH_ON);
            else
                display.drawRect(m_rect, _borda, CONTORNO_COLOR_CH_OFF);
        }

        display.drawFastVLine({{m_rect.p2.x, m_rect.p1.y}, {m_rect.p2}}, CONTORNO_COLOR);
        display.setTextFont(TEXT_SMALL);

        // Botões (modo, CV e outros)
        // Botões com texto branco e fundo azul
        positions.BUTTON_CHANNEL_NAME = {m_rect.p1.x + _borda + space + 2, ypos};
        drawButtonPower();

        positions.BUTTON_USE_GRAPHIC = {display.getCursorX() + space, ypos};
        drawButtonGraphicMode();

        positions.BUTTON_CURRENT_MODE = {display.getCursorX() + space, ypos};
        drawButtonMODE();

        positions.BUTTON_MEMORY = {display.getCursorX() + space, ypos};
        drawButtonMemory();

        positions.BUTTON_CONFIG = {display.getCursorX() + space, ypos};
        drawButtonConfig();
        // --- Seção principal com 3 grandes valores ---

        // Tensão (verde) - 0.000V
        positions.out_V = {m_rect.p1.x + _borda, display.getCursorY() + _space};
        drawV_out();

        // Corrente (azul) - 0.000A
        positions.out_A = {m_rect.p1.x + _borda, display.getCursorY() + (_space >> 1)};
        drawI_out();

        // Potência (magenta) - 0.000W
        positions.out_W = {m_rect.p1.x + _borda, display.getCursorY() + (_space >> 1)};
        drawW_out();

        TelaGrafica.graphicRect = {positions.out_V, {display.getCursorX(), display.getCursorY() - 2}}; // ajusta o tamanho do grafico para 120
        ypos = display.getCursorY() + _space;

        // INPUTs (rosa)

        positions.in_I = {m_rect.p1.x + _space, display.getCursorY() + _space};
        drawI_in();//N USADO

        positions.in_W = {m_rect.p1.x + _space, display.getCursorY() + _space};
        drawW_in();//USADO

        // -SETs (amarelo)

        size[1] = setNumberDigit.getSize();

        positions.BUTTON_SET_V.p1 = {m_rect.p1.x + _space, ypos};
        positions.BUTTON_SET_V.p2.x = positions.BUTTON_SET_V.p1.x + size[1].x - 1;
        drawSetDigit("V-SET", &button_V_SET, m_memoryFlags.DEFINED_CV, positions.BUTTON_SET_V, positions.NUMBER_DIGIT_V);

        positions.BUTTON_SET_A.p1 = {m_rect.p1.x + (m_rect.width() >> 1) + _space, ypos};
        positions.BUTTON_SET_A.p2.x = positions.BUTTON_SET_A.p1.x + size[1].x - 1;
        drawSetDigit("I-SET", &button_I_SET, m_memoryFlags.DEFINED_CC, positions.BUTTON_SET_A, positions.NUMBER_DIGIT_A);
        //-----------------------------------------------------------------------------

         // OUTPUTs (rosa)
        positions.mah = {m_rect.p1.x + _space, display.getCursorY() + _space};
        drawMah_out();

        positions.mwh = {m_rect.p1.x + _space, display.getCursorY() + _space};
        drawMwh_out();

        //  display.setTextFont(TEXT_SMALL);

        /*
        positions.NUMBER_DIGIT_V = positions.BUTTON_SET_V = {m_rect.p1.x + 70, ypos};
        positions.NUMBER_DIGIT_V.x += drawButton("V-SET", &button_V_SET, positions.BUTTON_SET_V).x - 1;

        positions.NUMBER_DIGIT_A = positions.BUTTON_SET_A = {m_rect.p1.x + 70, display.getCursorY() + 10};
        positions.NUMBER_DIGIT_A.x += drawButton("I-SET", &button_I_SET, positions.BUTTON_SET_A).x - 1;

        display.setFreeFont(TEXT_BOLD);
        drawSetDigit(m_flags.DEFINED_CV, positions.NUMBER_DIGIT_V);
        drawSetDigit(m_flags.DEFINED_CC, positions.NUMBER_DIGIT_A);
        */

        size[1].x = positions.NUMBER_DIGIT_A.x;
        size[1].y = positions.NUMBER_DIGIT_A.y + size[0].y;

        display.setFreeFont(nullptr);
        //  drawRect("CC", {size[1]}, TFT_WHITE, TFT_RED);
    }

private:
    NanoRect m_rect;
    const char *m_channelName;
    bool m_focus = false;
    /// 1 para modo grafico. 0 para modo digital
    bool m_useGraficMode = false;
    uint8_t m_old_CC_mode;
    double oldOutVolt = -1, oldOutAmpere = -1, oldOutWatts = -1;
    float oldInAmpere = -1, oldInWatts = -1;
    float m_old_mwh = -1, m_old_mah=-1;

public:
    bool m_onOffStatus;

    memoryFlags m_memoryFlags;

    graphic<150 + 1> TelaGrafica;
};
