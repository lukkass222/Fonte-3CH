#include <setNumberDigit.h>
#include <EncoderManager.h>
#include <interfaceFlags.h>
#include <globalFlags.h>

#pragma once

/**
 * exibe o mumber pick
 * usado para definir valores
 */
namespace SetNumberSetting
{
    using namespace input;
    
    SetNumberDigit<5> *setNumberDigit;

    bool setIndex = 0; // setando o digito?
    bool updateValue = 0;

    bool loop()
    {
        display.setTextSize(1);
        display.setFreeFont(TEXT_BOLD);
        //        using namespace Display;

        if (setIndex)
        {
            if (Encoder.wasReleased()) // sai da setagem do digito
            {
                updateValue = true;
                Encoder.setLimites(0, setNumberDigit->getLength());               // clamp as posiçoes
                Encoder.setPosition(setNumberDigit->getPosicaoSelecionada() + 1); // avança para o proximo digito
                setIndex = false;                                                 // sai da setagem do digito
                setNumberDigit->setTextSelectColor(TFT_YELLOW, TFT_BLACK);
            }
            else // seta o digito
            {
                setNumberDigit->setDigito(setNumberDigit->getPosicaoSelecionada(), Encoder.getPosition());
            }
        }
        else
        {
            setNumberDigit->selecionarDigito(Encoder.getPosition());

            if (Encoder.wasReleased())
            {
                if ((Encoder.getPosition() >= setNumberDigit->getLength())) // se nao tem um digito selecionado
                {
                    setNumberDigit->update(); // salva o valor na interface
                    Encoder.setLimites(0, 2); // quando exibir o yesNo
                    return true;              // sai da tela
                }
                else // se tem um digito selecionado entra na edição de digito
                {
                    setIndex = true;                                  // entra no modo de seleção do digito
                    Encoder.setLimites(0, 9);                         // clamp pros digitos
                    Encoder.setPosition(setNumberDigit->getDigito()); // continua do msm numero
                    setNumberDigit->setTextSelectColor(TFT_RED, TFT_BLACK);
                }
            }
            else if (updateValue)
            {
                updateValue = false;
                setNumberDigit->update(); // salva o valor na interface
            }
        }

        setNumberDigit->show(display);
        delay(100); // linha vermelha n ficar piscando
        return false;
    }
    /** inicia o numberpick */
    CallbackFunc start(SetNumberDigit<5> *setNumber)
    {
        setIndex = false;
        setNumberDigit = setNumber;

        setNumberDigit->selecionarDigito(0);
        Encoder.setPosition(setNumberDigit->getPosicaoSelecionada());
        Encoder.setLimites(0, setNumberDigit->getLength());
        setNumberDigit->setTextSelectColor(TFT_YELLOW, TFT_BLACK);
        
        return SetNumberSetting::loop;
    }
}