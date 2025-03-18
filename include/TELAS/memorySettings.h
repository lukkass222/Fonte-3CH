#include <interfaceFlags.h>
#include <EEPROM.h>
#include <globalFlags.h>
#include <EncoderManager.h>
#include <yesno.h>

#pragma once
/**
 * salva e carrega a memoria do tipo memoryFlags
 */
namespace MemorySetting
{
#define SINGLE
#define ALL_MEMORY 5    //NUMERO DE ITENS PARA EXIBIR
#define FINAL_DA_MEMORIA 3  //NA POSIÇÃO 2 E ONDE INICIA. NA 3 E ONDE TERMINA
#define ADDR_M0 GET_ADDR_CHANNEL_MEMORY(FINAL_DA_MEMORIA)   // pega o final da memoria do canal

#ifdef SINGLE       //COMPARTILHA A MEMORIA
#define GET_ADDR(ch, mm) (ADDR_M0 + (1 + sizeof(memoryFlags)) * mm) // uma memoria para todos os canais
#else
#define ADDR(mm) ((1 + sizeof(memoryFlags)) * mm)                      // posição da memoria
/***
 * ch: channal
 * mm: indice da memoria
 */
#define GET_ADDR(ch, mm) (ADDR_M0 + (ch * ADDR(ALL_MEMORY)) + ADDR(mm)) // uma memoria para cada canal

#endif

#define TITLE_LENGHT 50

    using namespace input;

    LcdGfxYesNo loadMemoryDialog = LcdGfxYesNo("", "load", "salve", "voltar");
    memoryFlags _flags_memory[ALL_MEMORY];
    const char *constListTitles[ALL_MEMORY];
    char listaTitles[ALL_MEMORY][TITLE_LENGHT];
    bool isLoadMemoryDialog;
    uint8_t _channelSelected;

    const char *criarTexto(char *buffer, uint8_t index, float v_valor, float i_valor)
    {
        const char *label = "M";
        const char *label2 = ":";
        const char *v_set = power_Titles[0];
        const char *I_set = power_Titles[1];

        // const int tamanho = snprintf(NULL, 0, "%s%u %s %.2f %s %.2f", label, index, v_set, v_valor, I_set, i_valor) + 1;
        //  Buffer para armazenar a string formatada
        //  static char buffer[tamanho];

        // Formata e armazena no buffer
        snprintf(buffer, TITLE_LENGHT, "%s%u %s%s%.3f %s%s%.3f", label, index, v_set, label2, v_valor, I_set, label2, i_valor);

        return buffer; // Retorna a string resultante
    }

    void loadMemory()
    {
        for (size_t i = 0; i < ALL_MEMORY; i++)
        {
            PRINT("memory pos ");
            PRINTLN(GET_ADDR(_channelSelected, i));
            EEPROM.get(GET_ADDR(_channelSelected, i), _flags_memory[i]);
        }
    }

    void loadTitles()
    {
        for (size_t i = 0; i < ALL_MEMORY; i++)
        {
            constListTitles[i] = criarTexto(listaTitles[i], i, _flags_memory[i].DEFINED_CV, _flags_memory[i].DEFINED_CC);
        }
    }

    bool loop()
    {
        display.setTextSize(1);

        if (isLoadMemoryDialog) //exibe o loadMemoryDialog
        {
            if (!isNOROTATION)   //move para um dos botoes
            {
                loadMemoryDialog.setSwapTo(display, Encoder.getPosition());
                // loadMemoryDialog.show(tft);
            }
            else if (Encoder.wasReleased())     //seleciona o botao
            {
                if (loadMemoryDialog.isCancel()) // voltar
                {
                    //       EEPROM.end();
                    return 1;
                    isLoadMemoryDialog = false;
                    menu2.show(display);
                }
                else if (loadMemoryDialog.isNo()) // salve
                {
                    EEPROM.put(GET_ADDR(_channelSelected, menu2.selection()), *currentMemoryflags);

                    PRINT(EEPROM.commit());
                    PRINTLN("salve");
                    //  EEPROM.end();

                    return 1;
                }
                else if (loadMemoryDialog.isYes()) // load
                {
                    EEPROM.get(GET_ADDR(_channelSelected, menu2.selection()), *currentMemoryflags);
                    PRINTLN("load");
                    //      EEPROM.end();
                    return 1;
                }
            }
        }
        else if (Encoder.wasReleased())      //inicia o loadMemoryDialog
        {
            isLoadMemoryDialog = true;
            loadMemoryDialog.show(display);
            PRINTLN("isLoadMemoryDialog 1");
        }
        else
        {
            moveMenu();
        }

        return 0;
    }

    CallbackFunc start(const uint8_t chSelected, const NanoRect &rect)
    {
        PRINTLN("start memory ");
        _channelSelected = chSelected;
        loadMemory();
        loadTitles();

        NanoPoint size = {15, 30};
        isLoadMemoryDialog = false;

        display.setTextSize(1);
        Encoder.setLimites(0, 2);

        menu2.setRect({rect.p1 + size, rect.p2 - size});
        menu2.setButtons(0);
        menu2.setItens(ALL_MEMORY, constListTitles);
        menu2.show(display);

        size.y = rect.p2.y >> 1;

        loadMemoryDialog.setRect({{rect.p1.x, size.y - size.x}, {rect.p2.x, size.y + size.x}});
        loadMemoryDialog.locateButtons(display);

        return MemorySetting::loop;
    }
}