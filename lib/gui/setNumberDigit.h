

#pragma once

// #include "../include/LCD_utils.h"
#include <canvas/rect.h>

#ifndef min
#define min(x, y) ((x) < (y) ? (x) : (y))
#endif

#define TFT_RED 0xF800 /* 255,   0,   0 */

// Classe para manipular um número de 5 dígitos
template <uint8_t numDigitos>
class SetNumberDigit
{
private:
  // const static uint8_t numDigitos = 5; // Número de dígitos
  uint8_t numDecimais = 3;
  float maxNumber = 99.999;
  int8_t digitos[numDigitos]; // Array que armazena os 5 dígitos separadamente
  int8_t posicaoSelecionada;  // Armazena qual dígito está selecionado
  int xPosCenter;             // Posição x para exibir o número
  int yPosCenter;             // Posição y para exibir o número
  int textSize;               // Tamanho do texto
  int digitoWidth;            // Espaçamento entre os dígitos
  const int xspace = 8;
  const int yspace = 6;

  float *gloabalSetting;

  uint32_t textcolor, textbgcolor;
  uint32_t textSelectColor, textSelectBgcolor;
  NanoRect m_rect;

  /// @return num^(expoent)
  const static uint pow(uint8_t num, uint8_t expoent)
  {
    uint multiplicador = 1;
    for (int i = 0; i < expoent; i++)
    {
      multiplicador *= num;
    }
    return multiplicador;
  }

public:
  // Construtor que inicializa o número com 0 e posição selecionada como 1
  SetNumberDigit(const NanoRect &rect = {});

  // Função para definir o tamanho do texto
  template <typename D>
  void setTextSize(D &d, int tamanho = 1)
  {
    textSize = tamanho;
    d.setTextSize(textSize); // Atualiza o tamanho do texto na tela
    //  show();            // Atualiza a exibição do número

    m_rect.p2.x = 0; // para atualizar o contorno
  }

  // Função para definir a posição do número na tela
  void setRect(const NanoRect &rect = {});

  /// Returns size of button in pixels
  const NanoPoint getSize();

  // Função para definir um número de 5 dígitos
  void setNumero(float numero);

  void setNumero(float *num)
  {
    gloabalSetting = num;
    setNumero(*num);
  }

  void setDecimais(uint8_t num);

  uint8_t getDecimais();

  void setMaxNumber(const float &v);

  // Função para obter o valor completo do número
  float getNumero();
  const uint8_t getLength() const;
  void update()
  {
    *gloabalSetting = getNumero();
  }

  // Função para obter um dígito específico (posição de 1 a 5)
  int getDigito();
  int getDigito(uint8_t posicao);

  // Função para definir um dígito específico (posição de 1 a 5, valor entre 0 e 9)
  void setDigito(int posicao, int valor);

  void setTextColor(uint32_t foreground, uint32_t background);

  void setTextSelectColor(uint32_t foreground, uint32_t background);

  // Função para selecionar um dígito (posição de 1 a 5)
  void selecionarDigito(uint8_t posicao);

  // Função para obter a posição do dígito atualmente selecionado
  int getPosicaoSelecionada();

  // Auto updates buttons size if it is not set
  template <typename D>
  void updateSize(D &d)
  {
    if (!m_rect.p2.x)
    {

      digitoWidth = d.textWidth("0") + 1; // * textSize; // Ajusta o espaçamento com base no tamanho do texto
                                          // uint_fast8_t width = d.textWidth("00.000");
      const uint_fast8_t width = digitoWidth * numDigitos + d.textWidth(".");

      m_rect.p2.x = m_rect.p1.x + width + 1 + xspace;

      xPosCenter = (m_rect.p1.x + (m_rect.width() + 1 - width) / 2);

      // xPosCenter = (m_rect.p1.x + 1);
      //  yPosCenter = (m_rect.p1.y + (m_rect.height() - yspace / 2 - height / 3 + 1));
    }

    if (!m_rect.p2.y)
    {
      const uint_fast8_t height = d.fontHeight();
      m_rect.p2.y = m_rect.p1.y + height + 1 + yspace;
      yPosCenter = m_rect.p1.y + (m_rect.height() - height) / 2;
    }
  }

  // Função para exibir o número na tela TFT com o formato 00.000
  template <typename D>
  void show(D &d)
  {
    updateSize(d);
    //  d.fillScreen(0x00); // Limpa a tela

    //  d.setTextDatum(9);

    // Configurações de exibição
    d.setTextColor(textcolor, textbgcolor, 1);
    d.drawRect(m_rect, d.getTextColor());

    // d.setTextSize(textSize); // Define o tamanho do texto
    d.setCursor(xPosCenter, yPosCenter); // Posição inicial do cursor
    // Loop para exibir todos os dígitos com o ponto decimal
    int16_t xpos = xPosCenter;
    for (int i = 0; i < numDigitos; i++)
    {
      if (i == posicaoSelecionada)
      {
        d.setTextColor(textSelectColor, textSelectBgcolor);
      }

      // Exibe o dígito
      // d.print(digitos[i]);
      d.drawNumber(digitos[i], xpos, d.getCursorY(), 1);

      // Se o dígito estiver selecionado, desenha uma linha embaixo dele
      if (i == posicaoSelecionada)
      {
        int _ypos = m_rect.p1.y + m_rect.height() - 1; // yPosCenter + d.fontHeight() + 4;
        d.drawLine(xpos, _ypos, xpos + digitoWidth, _ypos, TFT_RED);

        d.setTextColor(textcolor, textbgcolor);
      }

      xpos += digitoWidth;
      // Ajusta o cursor e imprime o ponto após os dois primeiros dígitos
      if (i == (numDigitos - 1) - numDecimais)
      {
        d.drawString(".", xpos, d.getCursorY());
        xpos += d.textWidth(".");
      }
    }

    //  d.setTextDatum(0);
  }
};

#include "setNumberDigit.cpp"
