#ifdef compile

#include <TFT_eSPI.h> // Biblioteca para a tela TFT
#include <canvas/rect.h>

// Inicialização da tela TFT
TFT_eSPI tft = TFT_eSPI(); // Criação do objeto da tela



// Classe para manipular um número de 5 dígitos
#include "setNumberDigit.h"

// Exemplo de uso da classe Numero5Digitos
SetNumberDigit numero;

void setup()
{
  Serial.begin(9600);

  // Inicializa a tela TFT
  tft.init();
  tft.setRotation(1);        // Define a orientação da tela
  tft.fillScreen(TFT_BLACK); // Limpa a tela

  // Definindo um número inicial
  numero.setNumero(24.058);
  numero.setTextSize(tft, 3);
  // Exibe o número inicial na tela
  numero.show(tft);

  Serial.println("Comandos disponíveis:");
  Serial.println("'select <posição>': Selecionar um dígito (1 a 5)");
  Serial.println("'set <valor>': Definir o valor do dígito selecionado (0 a 9)");
  Serial.println("'pos <x> <y>': Define a posição do número na tela");
  Serial.println("'size <tamanho>': Define o tamanho do número");
}

void loop()
{
  // Verifica se há dados disponíveis na Serial
  if (Serial.available() > 0)
  {
     tft.fillScreen(0x00); // Limpa a tela
    // Lê o comando da Serial
    String comando = Serial.readStringUntil('\n');
    comando.trim(); // Remove espaços em branco extras

    // Comando para selecionar um dígito
    if (comando.startsWith("select"))
    {
      int posicao = comando.substring(7).toInt(); // Obtém a posição do dígito
      numero.selecionarDigito(posicao);           // Atualiza o dígito selecionado
      Serial.print("Dígito ");
      Serial.print(posicao);
      Serial.println(" selecionado.");

      // Comando para alterar o valor do dígito selecionado
    }
    else if (comando.startsWith("set"))
    {
      int valor = comando.substring(4).toInt();                // Obtém o novo valor para o dígito
      numero.setDigito(numero.getPosicaoSelecionada(), valor); // Altera o dígito selecionado
      Serial.print("Dígito ");
      Serial.print(numero.getPosicaoSelecionada());
      Serial.print(" atualizado para: ");
      Serial.println(valor);

      // Comando para definir a posição do número na tela
    }
    else if (comando.startsWith("pos"))
    {
      int x = comando.substring(4, comando.indexOf(' ', 4)).toInt();  // Obtém o valor de x
      int y = comando.substring(comando.indexOf(' ', 4) + 1).toInt(); // Obtém o valor de y
      numero.setRect({x, y});                                        // Atualiza a posição do número
      Serial.print("Posição definida para: x=");
      Serial.print(x);
      Serial.print(", y=");
      Serial.println(y);

      // Comando para alterar o tamanho do texto
    }
    else if (comando.startsWith("size"))
    {
      int tamanho = comando.substring(5).toInt(); // Obtém o novo tamanho do texto
      numero.setTextSize(tft, tamanho);           // Atualiza o tamanho do texto
      Serial.print("Tamanho do texto atualizado para: ");
      Serial.println(tamanho);
    }
    else
    {
      Serial.println("Comando não reconhecido! Tente 'select', 'set', 'pos' ou 'size'.");
    }
    numero.show(tft);
  }
}

#endif