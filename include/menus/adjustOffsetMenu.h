#include <interfaceFlags.h>

#include <EncoderManager.h>
#include <./menus/subMenuLoop.h>
#include <./TELAS/drawSetConfig.h>
#include <./menus/adjustOffsetMenuVoltimetro.h>

#pragma once
/**
 * configura o channelFlags
 */
namespace adjustOffsetMenu
{
    const char *listTitlesArray[] = {
        "max Voltage",
        "min Voltage",
        "voltimetro",

        "max Amp",
        "min Amp",
        "set C... fator",

        "adc volts",
        "acs mv/A",
    };

    const uint8_t ALL_ITENS = lcd_gfx_array_length(listTitlesArray);

    bool max_offset_voltage();
    bool min_offset_voltage();
    bool test2();
    bool max_offset_amper();
    bool min_offset_amper();
    bool test4();
    bool adjust_max_adc_volts_to_acs712();
    bool adjust_acs712_mVperAmper();

    //  bool (*funcArraySubMenus[])(void)
    CallbackFunc funcArraySubMenus[] = {
        max_offset_voltage,
        min_offset_voltage,
        test2,
        max_offset_amper,
        min_offset_amper,
        test4,
        adjust_max_adc_volts_to_acs712,
        adjust_acs712_mVperAmper,
    };

    NanoRect m_rect;
    const char *amp = "Amperes:";

    bool loop()
    {
        return SubMenuLoop::Loop(m_rect);
    }

    /// configura o menu
    bool start(const NanoRect &rect)
    {
        m_rect = rect;

        menu2.setItens(ALL_ITENS, listTitlesArray, funcArraySubMenus);
        menu2.show(display);
        DrawSetConfig::dialogStart(rect);

        return 0;
    }

    /**
     * exibe o menu de salvar, apos tentar sair da tela de config
     */
    bool result;
    bool fghdg(const char *title, const char *label, float labelValue, float &editValue)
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

    bool max_offset_voltage()
    {
        return fghdg("ajuste voltage ", "Voltagem:", currentOutputValues->getVoltage(), currentChannelflags->MAX_CV);
    }

    bool min_offset_voltage()
    {
        return fghdg("ajuste voltage ", "Voltagem:", currentOutputValues->getVoltage(), currentChannelflags->MIN_CV);
    }

    int index = 0;
    bool test2()
    {
        /*
                bool result2;
                if (index == 0)
                {
                    currentMemoryflags->DEFINED_CV = 5;
                    result2 = DrawSetConfig::draw("voltage fator 1", "Voltagem:", currentOutputValues->getVoltage(), currentChannelflags->CV_FATOR[0], m_rect);
                    if (result2)
                        index++;
                }
                else if (index == 1)
                {
                    currentMemoryflags->DEFINED_CV = 15;
                    result2 = DrawSetConfig::draw("voltage fator 2", "Voltagem:", currentOutputValues->getVoltage(), currentChannelflags->CV_FATOR[1], m_rect);
                    if (result2)
                        index++;
                }
                else if (index == 2)
                {
                    currentMemoryflags->DEFINED_CV = 25;
                    result2 = fghdg("voltage fator 3", "Voltagem:", currentOutputValues->getVoltage(), currentChannelflags->CV_FATOR[2]);
                    if (result2)
                        index = 0;

                    return result2;
                }
        */

        /**SUBSTITUI O MENU pelo menu do voltimetro */
        return AdjustOffsetMenuVoltimetro::Start(m_rect);
    }

    bool max_offset_amper()
    {
        return fghdg("ajuste current ", amp, currentOutputValues->getCurrent(), currentChannelflags->MAX_CC);
    }

    bool min_offset_amper()
    {
        return fghdg("ajuste current ", amp, currentOutputValues->getCurrent(), currentChannelflags->MIN_CC);
    }

    bool test4()
    {
        return fghdg("current fator", amp, currentOutputValues->getCurrent(), currentChannelflags->CC_FATOR);
    }

    bool adjust_max_adc_volts_to_acs712()
    {
        return fghdg("Max input adc", amp, currentinputValues->getCurrent(), currentChannelflags->MAX_ADC_VOLTS);
    }

    bool adjust_acs712_mVperAmper()
    {
        return fghdg("ACS712 mV/A", amp, currentinputValues->getCurrent(), currentChannelflags->mVperAmp);
    }
}