

#pragma once

#include <interfaceLoop.h>

namespace Menu
{
    void menuLoop()
    {
        if (TelaAtual == nullptr)
        {
            TelaAtual = MainInterface::start();
            Serial.println(F(" TelaAtual is null"));
        }

        if (TelaSelecionada == nullptr)
        {
            TelaSelecionada = TelaAtual();
        }
        else if (TelaSelecionada())
        {
            PRINTLN(F(" TelaSelecionada is null"));
            TelaAtual = nullptr;
            TelaSelecionada = nullptr;
        }
        
        MainInterface::updateInterface();
    }
}