
#include <interfaceFlags.h>
#include "./TELAS/setNumberSettings.h"

#pragma once
/**
 * 
 */
namespace DrawSetConfig
{

    CallbackFunc drawItenLoop = nullptr;

    LcdGfxYesNo loadMemoryDialog = LcdGfxYesNo("", "salvar", "Sair", "Cancelar");
    bool isLoadMemoryDialog;

    typedef enum : uint8_t
    {
        NONE = 0,
        CANCEL = 1,
        EXIT = 2,
        SALVE = 3,

    } DIALOG_STATUS;

/**
 * inicia o yesNo dialogo
 */
    void dialogStart(const NanoRect &rect)
    {
        display.setTextFont(TEXT_SMALL);

        NanoPoint size = {15, rect.p2.y >> 1};
        loadMemoryDialog.setRect({{rect.p1.x, size.y - size.x}, {rect.p2.x, size.y + size.x}});
        loadMemoryDialog.locateButtons(display);
    }
    
/**
 * exibe o yesNo dialogo
 */
    DIALOG_STATUS diologLoop()
    {
        if (!isNOROTATION | isLoadMemoryDialog) // move para um dos botoes
        {
            isLoadMemoryDialog = false;
            loadMemoryDialog.setSwapTo(display,  input::Encoder.getPosition());
            // loadMemoryDialog.show(tft);
        }
        else if ( input::Encoder.wasReleased()) // seleciona o botao
        {
            if (loadMemoryDialog.isCancel()) // fecha o dialog
            {
                 input::Encoder.setLimites(0, setNumberDigit.getLength());  //volta para o numeropick como limite certo
                PRINTLN("cancelar");

                return DIALOG_STATUS::CANCEL;
            }
            else if (loadMemoryDialog.isNo()) // sai sem salvar
            {
                PRINTLN("EXIT");

                return DIALOG_STATUS::EXIT;
            }
            else if (loadMemoryDialog.isYes()) // sai e salva
            {
                PRINTLN("salve");

                return DIALOG_STATUS::SALVE;
            }
        }

        return DIALOG_STATUS::NONE;
    }

    /**
     * configura o numberpic
     */
    bool setNumberDigitStart(float &value, const NanoPoint &pos)
    {

        if (drawItenLoop == nullptr)
        {
            setNumberDigit.setMaxNumber(99.999);
            setNumberDigit.setRect({pos});
            setNumberDigit.setNumero(&value);
            setNumberDigit.setTextSize(display, 1);

            drawItenLoop = SetNumberSetting::start(&setNumberDigit);
        }
        else if (drawItenLoop())    //loop do numberPick
        {
            drawItenLoop = nullptr;
            isLoadMemoryDialog = true;
            return true;
        }

        return false;
    }
    /**
     * desenha a tela de configuração
     */
    bool draw(const char *title, const char *label1, float drawvalor, float &editValue, const NanoRect &rect)
    {
        display.drawRect(rect, CONTORNO_COLOR);
        display.setTextDatum(TC_DATUM);
        display.setCursor(rect.p1.x + (rect.width() >> 1), rect.p1.y + (rect.height() >> 4));
        display.drawString(title, display.getCursorX(), display.getCursorY()); // title
        display.setCursor(rect.p1.x + 5, display.getCursorY() + display.fontHeight() + 1);

        display.setTextDatum(TL_DATUM);
        display.drawString(label1, display.getCursorX(), display.getCursorY());
        display.setCursor(display.getCursorX() + display.textWidth(label1) + 5, display.getCursorY());
        display.drawFloat(drawvalor, 3, display.getCursorX(), display.getCursorY());

        display.setCursor(rect.p1.x + 5, display.getCursorY() + display.fontHeight() + 1);
        return setNumberDigitStart(editValue, {display.getCursorX(), display.getCursorY()});
    }

    bool draw(const char *title, const char *label1, int &drawvalor, int &editValue, const NanoRect &rect)
    {
        float valor = editValue / 1000.0f;
        bool result = draw(title, label1, drawvalor / 1000.0f, valor, rect);
        editValue = valor * 1000.0f;

        return result;
    }

}