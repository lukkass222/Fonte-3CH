#ifndef _NUMBER_TEMPLATE_CPP
#define _NUMBER_TEMPLATE_CPP
#include "setNumberDigit.h"

template <uint8_t numDigitos>
SetNumberDigit<numDigitos>::SetNumberDigit(const NanoRect &rect)
{
  for (int_fast8_t i = 0; i < numDigitos; i++)
  {
    digitos[i] = 0; // Inicializa todos os dígitos como 0
  }
  textcolor = textSelectColor = 0xffff;
  textbgcolor = textSelectBgcolor = 0x0000;
  posicaoSelecionada = -1; // Inicia com o primeiro dígito selecionado
  setRect(rect);
  textSize = 1; // Tamanho padrão do texto
                // tft.setTextSize(textSize); // Atualiza o tamanho do texto na tela
                //   calcularEspacamento();     // Calcula o espaçamento inicial
}

template <uint8_t numDigitos>
void SetNumberDigit<numDigitos>::setNumero(float numero)
{
  uint num = numero * pow(10, numDecimais); // Multiplica por 10^(numDecimais) para preservar casas decimais
  for (int_fast8_t i = numDigitos - 1; i >= 0; i--)
  {
    digitos[i] = num % 10; // Separa o último dígito
    num /= 10;             // Remove o último dígito do número
  }
  //  show(); // Atualiza a tela quando o número é definido
}

template <uint8_t numDigitos>
void SetNumberDigit<numDigitos>::setDecimais(uint8_t num)
{
  numDecimais = num;
}

template <uint8_t numDigitos>
uint8_t SetNumberDigit<numDigitos>::getDecimais()
{
  return numDecimais;
}

template <uint8_t numDigitos>
void SetNumberDigit<numDigitos>::setMaxNumber(const float &max_number)
{
  maxNumber = max_number;
}

template <uint8_t numDigitos>
float SetNumberDigit<numDigitos>::getNumero()
{
  float inteiro = 0;
  for (int_fast8_t i = 0; i < numDigitos; i++)
  {
    inteiro = inteiro * 10 + digitos[i]; // Junta os dígitos
  }

  // return inteiro / pow(10, numDecimais);         // Divide para ajustar o ponto decimal
  return min(inteiro / pow(10, numDecimais), maxNumber); // Divide por 10^(numDecimais) para obter o número real
}

template <uint8_t numDigitos>
const uint8_t SetNumberDigit<numDigitos>::getLength() const
{
  return numDigitos;
}

template <uint8_t numDigitos>
int SetNumberDigit<numDigitos>::getDigito(uint8_t posicao)
{
  if (posicao < numDigitos)
  {
    return digitos[posicao]; // Retorna o dígito da posição (ajuste para 0-based)
  }
  return -1; // Retorna -1 se a posição for inválida
}

template <uint8_t numDigitos>
void SetNumberDigit<numDigitos>::setDigito(int posicao, int valor)
{
  if (posicao < numDigitos && valor >= 0 && valor <= 9)
  {
    digitos[posicao] = valor; // Define o valor no dígito específico
    //  show();                       // Atualiza a tela quando o dígito é alterado
  }
}

template <uint8_t numDigitos>
void SetNumberDigit<numDigitos>::selecionarDigito(uint8_t posicao)
{
  if (posicao < numDigitos)
  {
    posicaoSelecionada = posicao; // Atualiza a posição selecionada
    //  show();               // Atualiza a tela com a nova seleção
  }
  else
    posicaoSelecionada = -1;
}

template <uint8_t numDigitos>
void SetNumberDigit<numDigitos>::setRect(const NanoRect &rect)
{
  m_rect = rect;
  xPosCenter = rect.p1.x;
  yPosCenter = rect.p1.y;
  //  show(); // Atualiza a exibição do número
}

template <uint8_t numDigitos>
const NanoPoint SetNumberDigit<numDigitos>::getSize()
{
  return m_rect.size();
}

template <uint8_t numDigitos>
int SetNumberDigit<numDigitos>::getDigito()
{
  return getDigito(posicaoSelecionada);
}

template <uint8_t numDigitos>
void SetNumberDigit<numDigitos>::setTextColor(uint32_t foreground, uint32_t background)
{
  textcolor = foreground;
  textbgcolor = background;
}

template <uint8_t numDigitos>
void SetNumberDigit<numDigitos>::setTextSelectColor(uint32_t foreground, uint32_t background)
{
  textSelectColor = foreground;
  textSelectBgcolor = background;
}

template <uint8_t numDigitos>
int SetNumberDigit<numDigitos>::getPosicaoSelecionada()
{
  return posicaoSelecionada;
}

#endif