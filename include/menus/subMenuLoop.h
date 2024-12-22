#include <interfaceFlags.h>
#include <globalFlags.h>
#include <EncoderManager.h>

#pragma once

namespace SubMenuLoop
{
    CallbackFunc itemLoop = nullptr;

    bool Loop(const NanoRect &m_rect)
    {
        if (itemLoop == nullptr)
        {
            moveMenu();

            if ( input::Encoder.wasReleased())
            {
                if (m_ButtonArray[0]->isActive())
                {
                    return true; // sai do menu
                }

                itemLoop = menu2.getItem();

                display.fillRect(m_rect, TFT_BACKGROUND);
            }
        }
        else if (itemLoop()) // reinicia o memu
        {
            itemLoop = nullptr;
            display.setTextSize(1);
            menu2.show(display);
        }

        return false;
    }

}