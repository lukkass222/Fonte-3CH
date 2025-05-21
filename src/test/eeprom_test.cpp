#ifdef compile

#include <EEPROM.h>

void setup()
{
    Serial.begin(9600);
    while (!Serial)
        ;
}

void loop()
{

    if (Serial.available() > 0)
    {
        // Lê o comando da Serial
        String comando = Serial.readStringUntil('\n');
        comando.trim(); // Remove espaços em branco extras

        // Comando para selecionar um dígito
        // if (comando.startsWith("s"))

        int posicao = comando.toInt(); // Obtém a posição do dígito

        Serial.print("Dígito ");
        Serial.println(posicao);
        delay(2000);

        // Comando para alterar o valor do dígito selecionado

        if (!EEPROM.begin(512))
        {
            Serial.println("EEPROM failed to initialise");
            return;
        }
        else
        {
            Serial.println("EEPROM initialised");
        }

        delay(1000);

        for (int x = 0; x < 100; x++)
        {
            EEPROM.write(x, posicao);
            delay(1);
        }

        EEPROM.end();

        delay(1000);

        EEPROM.begin(512);

        for (size_t i = 0; i < 100; i++)
        {
            byte inByte = EEPROM.read(i);
            Serial.print("read ");
            Serial.print(i);
            Serial.print(" ");
            Serial.println(inByte);
        }
    }
}

#endif