#include <interfaceFlags.h>
#include <globalFlags.h>

#pragma once

/**
 * configura o mode de operação da fonte se CC, CV e BAT
 */
namespace correntModoSetting
{
    LcdGfxButton *button_MODE = nullptr;
    NanoRect rec;
    uint8_t flag = 0;

    bool loop()
    {
        //    using namespace Display;

        flag += 2;

        if (flag > 2)
            flag = 0;

        currentMemoryflags->CorrentMode = (CORENT_MODE)flag; // lista vai de 0 a 2

        button_MODE->setTitle(correntModesTitles[flag]); // lista vai de 0 a 2
                                                         //   tft.fillRect(rec, TFT_BACKGROUND);
                                                         //   button_MODE->setRect({rec.p1});
                                                         // button_MODE->show(display);

        return true;
    }

    CallbackFunc start(LcdGfxButton *button)
    {
        button_MODE = button;
        flag = currentMemoryflags->CorrentMode;
        rec = button_MODE->getRect();
        return correntModoSetting::loop;
    }
}