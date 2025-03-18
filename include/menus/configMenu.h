#include <interfaceFlags.h>

#include <EncoderManager.h>
#include <./menus/adjustOffsetMenu.h>
#include <./menus/buzzerMenu.h>

#pragma once
/**
 * menu de configuraçoes
 * executa no managerMenu.h
 */
namespace configSetting     
{
    CallbackFunc start(const NanoRect &rect);

    bool adjust_offset_menu();
    bool adjust_buzzer_setting();

    //  bool (*funcArraySubMenus[])(void)
    CallbackFunc funcArraySubMenus[] = {
        adjust_offset_menu,
        adjust_buzzer_setting,
    };

    const char *listTitlesArray[] = {
        "Offsets",
        "buzzer",
    };

    const uint8_t ALL_ITENS = lcd_gfx_array_length(listTitlesArray);
    NanoRect m_rect;
    bool initialize = 0;
    CallbackFunc subMenuLoop = nullptr;

    bool loop() // loop do menu
    {
        display.setTextSize(1);
        display.setFreeFont(TEXT_BOLD);

        if (subMenuLoop == nullptr)
        {
            moveMenu();

            if ( input::Encoder.wasReleased())
            {
                if (m_ButtonArray[0]->isActive())
                {
                    return true; // sai do menu
                }

                subMenuLoop = menu2.getItem();
            }
        }
        else if (subMenuLoop()) //CHAMA O SUB MENU SELECIONADO
        {
            configSetting::start(m_rect);// reinicia o memu
            PRINTLN((" subMenuLoop is null"));
        }

        return false;
    }

    CallbackFunc start(const NanoRect &rect)
    {
        display.setTextSize(1);
        display.setFreeFont(TEXT_BOLD);

        initialize = true;
        subMenuLoop = nullptr;

        m_rect = rect;
        m_ButtonArray[0]->setTitle("exit");
        m_ButtonArray[0]->setRect({rect.p1, {rect.p2.x, 0}});
        m_ButtonArray[0]->updateSize(display);

        menu2.setRect({{rect.p1.x, rect.p1.y + m_ButtonArray[0]->getSize().y}, {rect.p2}});
        menu2.setItens(ALL_ITENS, listTitlesArray, funcArraySubMenus);
        menu2.setButtons(1, m_ButtonArray);
        menu2.show(display);

        setNumberDigit.setDecimais(3);
        setNumberDigit.setMaxNumber(99.999);
        
        return configSetting::loop;
    }

    bool adjust_offset_menu()
    {
        if (initialize)
        {
            initialize = adjustOffsetMenu::start(m_rect);
        }

        initialize = adjustOffsetMenu::loop();

        return initialize;
    }

    bool adjust_buzzer_setting()
    {
        if (initialize)
        {
            initialize = BuzzerMenu::Start(m_rect);
        }

        initialize = BuzzerMenu::Loop();

        return initialize;
    }

}