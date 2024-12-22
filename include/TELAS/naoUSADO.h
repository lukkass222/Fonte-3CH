// ---------------------------NAO USADO--------------------------------------------------------------
// ---------------------------NAO USADO--------------------------------------------------------------
// ---------------------------NAO USADO--------------------------------------------------------------
// ---------------------------NAO USADO--------------------------------------------------------------
// ---------------------------NAO USADO--------------------------------------------------------------
// ---------------------------NAO USADO--------------------------------------------------------------
// ---------------------------NAO USADO--------------------------------------------------------------
// ---------------------------NAO USADO--------------------------------------------------------------
// ---------------------------NAO USADO--------------------------------------------------------------
#include <interfaceFlags.h>
#include <EncoderManager.h>
#include <globalFlags.h>

#include "./TELAS/setNumberSettings.h"

#pragma once

namespace baseConfigs
{
    bool setNumberDigitStart(float &value, const NanoRect &rect)
    {
        display.drawFloat(value, 3, rect.width() >> 2, rect.height() >> 1);

        if (drawItenLoop == nullptr)
        {
            setNumberDigit.setMaxNumber(99.999);
            setNumberDigit.setRect({rect.p1.x + 5, rect.p1.y + 30});
            setNumberDigit.setNumero(&value);
            setNumberDigit.setTextSize(display, 1);

            drawItenLoop = SetNumberSetting::start(&setNumberDigit);
        }
        else if (drawItenLoop())
        {
            drawItenLoop = nullptr;
            return true;
        }

        return false;
    }

    bool draw_MAX_CV(const NanoRect &rect)
    {
        display.drawRect(rect, CONTORNO_COLOR);
        display.drawFloat(currentOutputValues->getVoltage(), 3, rect.p1.x, rect.p1.y);

        return setNumberDigitStart(currentChannelflags->MAX_CV, rect);
    }

    bool draw_CV_Fator(const NanoRect &rect)
    {
        display.drawRect(rect, CONTORNO_COLOR);
        display.drawFloat(currentOutputValues->getVoltage(), 3, rect.p1.x, rect.p1.y);

        return setNumberDigitStart(currentChannelflags->CV_FATOR, rect);
    }

    bool draw_CC_Fator(const NanoRect &rect)
    {

        display.drawRect(rect, CONTORNO_COLOR);
        display.drawFloat(currentOutputValues->getCurrent(), 3, rect.p1.x, rect.p1.y);

        return setNumberDigitStart(currentChannelflags->CC_FATOR, rect);
    }

    bool draw_Max_CC(const NanoRect &rect)
    {
        display.drawRect(rect, CONTORNO_COLOR);
        display.drawFloat(currentOutputValues->getCurrent(), 3, rect.p1.x, rect.p1.y);

        return setNumberDigitStart(currentChannelflags->MAX_CC, rect);
    }

}
