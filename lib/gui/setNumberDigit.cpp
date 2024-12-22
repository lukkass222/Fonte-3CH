
#include "setNumberDigit.h"

SetNumberDigit::SetNumberDigit(const NanoRect &rect)
{
  for (int_fast8_t i = 0; i < count; i++)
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

void SetNumberDigit::setNumero(float numero)
{
  uint num = numero * 1000; // Multiplica por 1000 para preservar até os milésimos
  for (int_fast8_t i = count - 1; i >= 0; i--)
  {
    digitos[i] = num % 10; // Separa o último dígito
    num /= 10;             // Remove o último dígito do número
  }
  //  show(); // Atualiza a tela quando o número é definido
}

void SetNumberDigit::setMaxNumber(const float &max_number)
{
  maxNumber = max_number;
}

float SetNumberDigit::getNumero()
{
  uint inteiro = 0;
  for (int_fast8_t i = 0; i < count; i++)
  {
    inteiro = inteiro * 10 + digitos[i]; // Junta os dígitos
  }

  return min( (inteiro / 1000.0), maxNumber); // Divide por 1000 para obter o número real
}

const uint8_t SetNumberDigit::getLength() const
{
  return count;
}

int SetNumberDigit::getDigito(uint8_t posicao)
{
  if (posicao < count)
  {
    return digitos[posicao]; // Retorna o dígito da posição (ajuste para 0-based)
  }
  return -1; // Retorna -1 se a posição for inválida
}

void SetNumberDigit::setDigito(int posicao, int valor)
{
  if (posicao < count && valor >= 0 && valor <= 9)
  {
    digitos[posicao] = valor; // Define o valor no dígito específico
    //  show();                       // Atualiza a tela quando o dígito é alterado
  }
}

void SetNumberDigit::selecionarDigito(uint8_t posicao)
{
  if (posicao < count)
  {
    posicaoSelecionada = posicao; // Atualiza a posição selecionada
    //  show();               // Atualiza a tela com a nova seleção
  }
  else
    posicaoSelecionada = -1;
}

void SetNumberDigit::setRect(const NanoRect &rect)
{
  m_rect = rect;
  xPosCenter = rect.p1.x;
  yPosCenter = rect.p1.y;
  //  show(); // Atualiza a exibição do número
}

const NanoPoint SetNumberDigit::getSize()
{
  return m_rect.size();
}

int SetNumberDigit::getDigito()
{
  return getDigito(posicaoSelecionada);
}

void SetNumberDigit::setTextColor(uint32_t foreground, uint32_t background)
{
  textcolor = foreground;
  textbgcolor = background;
}

void SetNumberDigit::setTextSelectColor(uint32_t foreground, uint32_t background)
{
  textSelectColor = foreground;
  textSelectBgcolor = background;
}

int SetNumberDigit::getPosicaoSelecionada()
{
  return posicaoSelecionada;
}