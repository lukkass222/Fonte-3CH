

#include <globalFlags.h>
#include <./menus/subMenuLoop.h>
#include <./TELAS/drawSetConfig.h>
#include <EEPROM.h>

#pragma once

namespace AdjustOffsetMenuVoltimetro
{
    bool adjust(float volts);

    bool adjust_0();
    bool adjust_030();
    bool adjust_060();
    bool adjust_090();
    bool adjust_3();
    bool adjust_6();
    bool adjust_9();
    bool adjust_12();
    bool adjust_15();
    bool adjust_18();
    bool adjust_21();
    bool adjust_24();
    bool adjust_27();
    bool adjust_30();

    CallbackFunc funcArraySubMenus[] = {
        adjust_0,
        adjust_030,
        adjust_060,
        adjust_090,
        adjust_3,
        adjust_6,
        adjust_9,
        adjust_12,
        adjust_15,
        adjust_18,
        adjust_21,
        adjust_24,
        adjust_27,
        adjust_30,
    };

    const char *listTitlesArray[] = {
        "adjust 0mV",
        "adjust 300mV",
        "adjust 600mV",
        "adjust 900mV",
        "adjust 3V",
        "adjust 6V",
        "adjust 9V",
        "adjust 12V",
        "adjust 15V",
        "adjust 18V",
        "adjust 21V",
        "adjust 24V",
        "adjust 27V",
        "adjust 30V",
    };

    NanoRect m_rect;

    bool Loop()
    {
        // return 1 sair, 0 ficar
        return SubMenuLoop::Loop(m_rect); // loop do menu
    }

    bool Start(const NanoRect &rect)
    {
        setNumberDigit.setDecimais(4);
        setNumberDigit.setMaxNumber(1.0000);
        m_rect = rect;
        menu2.setItens(lcd_gfx_array_length(listTitlesArray), listTitlesArray, funcArraySubMenus);

        //   DrawSetConfig::dialogStart(rect);

        return true;
    }

    bool result;
    bool drawConfig(const char *title, const char *label, float labelValue, float &editValue)
    {
        using namespace DrawSetConfig;

        if (!result)
            result = DrawSetConfig::draw(title, label, labelValue, editValue, m_rect);
        else
        {
            display.setTextFont(TEXT_SMALL);
            DIALOG_STATUS r = DrawSetConfig::diologLoop();
            switch (r)
            {
            case SALVE:
                EEPROM.put(GET_ADDR_CHANNEL_MEMORY(CHANNEL_SELECTED), *currentChannelflags);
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

    bool adjust(float volts)
    {
        currentMemoryflags->DEFINED_CV = volts;
        return drawConfig(listTitlesArray[menu2.selection()], "Voltagem:", currentOutputValues->getVoltage(), currentChannelflags->IN_CV_FATOR[menu2.selection()]);
    }

    bool adjust_0()
    {
        return adjust(0);
    }
    bool adjust_030()
    {
        return adjust(0.300);
    }
    bool adjust_060()
    {
        return adjust(0.600);
    }
    bool adjust_090()
    {
        return adjust(0.900);
    }
    bool adjust_3()
    {
        return adjust(3);
    }
    bool adjust_6()
    {
        return adjust(6);
    }
    bool adjust_9()
    {
        return adjust(9);
    }
    bool adjust_12()
    {
        return adjust(12);
    }
    bool adjust_15()
    {
        return adjust(15);
    }
    bool adjust_18()
    {
        return adjust(18);
    }
    bool adjust_21()
    {
        return adjust(21);
    }
    bool adjust_24()
    {
        return adjust(24);
    }
    bool adjust_27()
    {
        return adjust(27);
    }
    bool adjust_30()
    {
        return adjust(30);
    }

}