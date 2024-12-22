

#include <buzzer.h>
#include <globalFlags.h>
#include <./menus/subMenuLoop.h>
#include <./TELAS/drawSetConfig.h>

#pragma once

namespace BuzzerMenu
{
    bool adjust_frequencia();
    bool adjust_duration();

    CallbackFunc funcArraySubMenus[] = {
        adjust_frequencia,
        adjust_duration,
    };

    const char *listTitlesArray[] = {
        "frequencia",
        "duration",
    };

    NanoRect m_rect;

    bool Loop()
    {
        return SubMenuLoop::Loop(m_rect);
    }

    bool Start(const NanoRect &rect)
    {
        m_rect = rect;
        menu2.setItens(lcd_gfx_array_length(listTitlesArray), listTitlesArray, funcArraySubMenus);
        menu2.show(display);

        DrawSetConfig::dialogStart(rect);

        return false;
    }

    bool result;
    bool drawConfig(const char *title, const char *label, int labelValue, int &editValue)
    {
        using namespace DrawSetConfig;

        if (!result)
            result = DrawSetConfig::draw(title, label, labelValue, editValue, m_rect);
        else
        {
            currentGlobalFlags.duration =  input::ChannelChange.duration =  input::Encoder.duration;
            currentGlobalFlags.frequency =  input::ChannelChange.frequency =  input::Encoder.frequency;

            display.setTextFont(TEXT_SMALL);
            DIALOG_STATUS r = DrawSetConfig::diologLoop();
            switch (r)
            {
            case SALVE:
                EEPROM.put(GET_ADDR_GLOBAL_MEMORY, currentGlobalFlags);
                PRINT(EEPROM.commit());
            case EXIT:
                result = false;
                display.setFreeFont(TEXT_BOLD);
                return true;

            case DIALOG_STATUS::CANCEL:
                result = false;
                display.fillRect(m_rect, TFT_BACKGROUND);
            case NONE:
            default:
                break;
            }
        }

        return false;
    }

    bool adjust_frequencia()
    {
        return drawConfig("freq... buzzer", "fre:",  input::Encoder.frequency,  input::Encoder.frequency);
    }

    bool adjust_duration()
    {
        return drawConfig("time buzzer", "time:",  input::Encoder.duration,  input::Encoder.duration);
    }

}