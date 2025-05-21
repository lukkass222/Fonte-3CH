
#include <channelInterface.h>

#include "./menus/configMenu.h"
#include "powerChannelStatus.h"

#pragma once

typedef enum : uint_fast8_t
{
    OFF = 0,
    ON = 1,
} CH_STATUS;
/// @brief controla a parte da interface
namespace MainInterface
{
    int_fast8_t old_menu_position = 0;

    drawCH CH1("CH 1", 1, RECT_CH1);
    drawCH CH2("CH 2", 2, RECT_CH2);
    drawCH CH3("CH 3", 3, RECT_CH3);

    drawCH *m_chArray[] = {
        &CH1,
        &CH2,
        &CH3,
    };

#define CH_SELECTED(i) (i == CHANNEL_SELECTED)
#define CH_SET(i) (CHANNEL_SELECTED = i)
#define CH_GET (m_chArray[CHANNEL_SELECTED])

    /// @brief atualiza os canais nao selecionados
    void updateInterface()
    {
        //  if (isFree)
        {
            for (uint_fast8_t i = 0; i < CHANNEL_COUNT; i++)
            {
                m_chArray[i]->checkCCMode();

                if (!CH_SELECTED(i))
                {
                    if (m_chArray[i]->isGraphicMode())
                    {
                        m_chArray[i]->TelaGrafica.loop(m_chArray[i]->outputValues.getVoltage(), m_chArray[i]->outputValues.getCurrent());
                    }
                    else
                    {
                        m_chArray[i]->drawV_out();
                        m_chArray[i]->drawI_out();
                        m_chArray[i]->drawW_out();
                    }

                    m_chArray[i]->drawMah_out();
                    m_chArray[i]->drawMwh_out();
                    m_chArray[i]->drawI_in();
                    m_chArray[i]->drawW_in();
                    m_chArray[i]->drawFator();
                }
            }
        }
    }

    CallbackFunc loop()
    {
        display.setTextFont(TEXT_SMALL);
        moveMenu();

        if (input::ChannelChange.wasReleased()) // muda o chanal selecionado
        {
            PRINTLN("CHANNEL_SELECTED ++");
            CHANNEL_SELECTED++;
            uint_fast8_t count = lcd_gfx_array_length(m_chArray);

            if (CHANNEL_SELECTED > (count - 1))
                CHANNEL_SELECTED = 0;

            for (int_fast8_t i = count - 1; i > -1; i--)
            {
                m_chArray[i]->setFocus(CH_SELECTED(i));
            }

            menu2.show(display);
        }

        if (input::ChannelOnOffButton.wasReleased()) // habilita o canal selecionado
        {
            old_menu_position = menu2.getButtonsSelection();
            CH_GET->setPowerStatus(!CH_GET->isPower());
            return PowerChannelStatus::start(CH_GET->isPower());
        }

        if (input::Encoder.wasReleased())
        {
            PRINTLN("Encoder wasReleased ");

            old_menu_position = menu2.getButtonsSelection();

            if (button_CH.isActive()) // habilita o canal selecionado
            {
                CH_GET->setPowerStatus(!CH_GET->isPower());
                return PowerChannelStatus::start(CH_GET->isPower());
            }
            else if (button_graphic_MODE.isActive())
            {
                CH_GET->setGraficMode(!CH_GET->isGraphicMode());
                button_graphic_MODE.setTitle(channel_use_graphic_Titles[CH_GET->isGraphicMode()]);
                button_graphic_MODE.show(display);
            }
            else if (button_C_MODE.isActive())
            {
                return correntModoSetting::start(&button_C_MODE);
            }
            else if (button_MEMORY.isActive())
            {
                return MemorySetting::start(CHANNEL_SELECTED, CH_GET->getRect());
            }
            else if (button_V_SET.isActive())
            {
                return SetNumberSetting::start(CH_GET->getSettingVset());
            }
            else if (button_I_SET.isActive())
            {
                return SetNumberSetting::start(CH_GET->getSettingIset());
            }
            else if (button_CONFIG.isActive())
            {
                return configSetting::start(CH_GET->getRect());
            }
        }
        else
        {
            if (CH_GET->isGraphicMode())
            {
                CH_GET->TelaGrafica.loop(CH_GET->outputValues.getVoltage(), CH_GET->outputValues.getCurrent());
            }
            else
            {
                CH_GET->drawV_out();
                CH_GET->drawI_out();
                CH_GET->drawW_out();
            }

            CH_GET->drawMah_out();
            CH_GET->drawMwh_out();
            CH_GET->drawI_in();
            CH_GET->drawW_in();
            CH_GET->drawFator();
        }

        return (CallbackFunc) nullptr;
    }

    CallbackFunc2 start() // inicia a interface
    {
        look();
        // if( lockVariable())
        // if (xSemaphoreTake(mutex, portMAX_DELAY)) // Tenta pegar o mutex
        {
            uint_fast8_t count;

            count = lcd_gfx_array_length(m_chArray);

            CH_GET->checkPowerLimit();

            for (int_fast8_t i = count - 1; i > -1; i--)
            {
                bool isBat = m_chArray[i]->m_memoryFlags.CorrentMode == CORENT_MODE::BAT;
                if (isBat)
                    m_chArray[i]->setGraficMode(isBat);

                m_chArray[i]->setFocus(CH_SELECTED(i));
                m_chArray[i]->TelaGrafica.begin(!isBat);
            }

            count = lcd_gfx_array_length(m_ButtonArray);

            input::Encoder.setLimites(0, count - 1);

            menu2.setButtons(count, m_ButtonArray);
            menu2.setRect({RECT_CH1.p1, RECT_CH3.p2});
            menu2.setItens(0);
            menu2.setButtonsSelection(old_menu_position);
            menu2.show(display);
        }

        unlook();
        return MainInterface::loop;
    }
}
