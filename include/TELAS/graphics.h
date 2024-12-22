
#include <baseChannel.h>

#pragma once

TFT_eSprite graphSprite = TFT_eSprite(&display); // Sprite para evitar pisca-pisca
// Define constantes

int PLOT_INTERVAL = 100;        // Intervalo em milissegundos para plotar novos pontos
#define VOLTAGE_COLOR TFT_GREEN // Cor para a linha de tensão
#define CURRENT_COLOR TFT_CYAN  // Cor para a linha de corrente

template <uint GRAPH_WIDTH>
class graphic
{

protected:
    uint8_t GRAPH_HEIGHT = 100; // Altura do gráfico
    uint8_t fontHeight;
    uint8_t textWidth;

private:
    // Variáveis globais
    float voltageValues[GRAPH_WIDTH]; // Array para armazenar valores de tensão
    float currentValues[GRAPH_WIDTH]; // Array para armazenar valores de corrente
                                      // uint_fast8_t GRAPH_WIDTH; // Largura do gráfico

public:
    NanoRect graphicRect;

    // Variáveis para manter o controle de máximo e mínimo
    float m_max = 0;       // Valor máximo de corrente
    float m_min = INT_MAX; // Valor mínimo de corrente

    graphic()
    {
        // Inicializa arrays com valores zeros
        for (int i = 0; i < GRAPH_WIDTH; i++)
        {
            voltageValues[i] = 0;
            currentValues[i] = 0;
        }
    }

    float getMax()
    {
        return m_max;
    }

    float getMin()
    {
        return m_min;
    }

    void begin()
    {
        // Configura o sprite com as dimensões do gráfico e o fundo preto

        fontHeight = graphSprite.fontHeight();
        textWidth = graphSprite.textWidth("0.000");
        GRAPH_HEIGHT = graphicRect.height();
        graphSprite.setCursor(0, 0, TEXT_SMALL);
        graphSprite.createSprite(GRAPH_WIDTH, GRAPH_HEIGHT);
        graphSprite.fillSprite(BACKGROUND_COLOR);

        GRAPH_HEIGHT = (GRAPH_HEIGHT - fontHeight);
    }

    void loop(float voltage, float current)
    {
        // Atualiza gráfico e imprime valores no Serial
        updateGraph(voltage, current);
#ifdef DEBUG_GRAPHIC
        printSerialValues(voltage, current); // Chamada após atualização do gráfico
#endif
        delay(PLOT_INTERVAL); // Aguarda o intervalo para próxima atualização
    }

private:
    // Função para atualizar o gráfico
    void updateGraph(float voltage, float current)
    {
        // Desloca o gráfico para esquerda para fazer espaço para novos pontos
        shiftGraph();
        // Desenha a linha até o novo ponto no final do gráfico
        plotLine(GRAPH_WIDTH - 1, voltage, current);

        graphSprite.setCursor(2, 1, TEXT_SMALL); // embaixo da linha da borda
        graphSprite.setTextColor(VOLTAGE_COLOR);

        graphSprite.print(voltage, 3);
        graphSprite.print(power_Titles[0]);

        graphSprite.setCursor(GRAPH_WIDTH >> 1, 1);
        graphSprite.setTextColor(CURRENT_COLOR);

        graphSprite.print(current, 3);
        graphSprite.print(power_Titles[1]);

        graphSprite.setTextColor(CONTORNO_COLOR);
        graphSprite.setCursor(GRAPH_WIDTH - textWidth, 1);
        
        graphSprite.print(m_max);

        graphSprite.setCursor(GRAPH_WIDTH - textWidth, GRAPH_HEIGHT ); // +1 pro texto no ficar em junto da borda
        graphSprite.print(m_min);

        // Renderiza o sprite na tela em uma única operação
        graphSprite.pushSprite(graphicRect.p1.x, graphicRect.p1.y);
    }

    // Função para deslocar os pontos do gráfico para a esquerda
    void shiftGraph()
    {
        // Redefine os limites antes de recalculá-los com os valores visíveis
        m_max = INT_MIN;
        m_min = INT_MAX;

        for (int x = 1; x < GRAPH_WIDTH; x++)
        {
            // Atualiza arrays com valores deslocados
            voltageValues[x - 1] = voltageValues[x];
            currentValues[x - 1] = currentValues[x];

            // Atualiza os limites de escala com base nos valores visíveis
            updateScale(voltageValues[x - 1], currentValues[x - 1]);
        }

        graphSprite.fillSprite(BACKGROUND_COLOR); // Limpa o gráfico

        graphSprite.drawRect(0, 0,
                             GRAPH_WIDTH,
                             (GRAPH_HEIGHT + fontHeight),
                             CONTORNO_COLOR);

        for (int x = 1; x < GRAPH_WIDTH; x++)
            plotLine(x - 1, voltageValues[x - 1], currentValues[x - 1]); // Desenha as linhas deslocadas
    }

    // Função para desenhar linhas conectando pontos no gráfico
    void plotLine(int x, float voltage, float current)
    {
        // Salva valores no final do array
        voltageValues[x] = voltage;
        currentValues[x] = current;

        // Conecta o ponto anterior ao ponto atual para tensão
        if (x > 0)
        {
            int y1_voltage = mapValue(voltageValues[x - 1], m_min, m_max);
            int y2_voltage = mapValue(voltage, m_min, m_max);
            graphSprite.drawLine(x - 1, GRAPH_HEIGHT -2- y1_voltage, x, GRAPH_HEIGHT -2- y2_voltage, VOLTAGE_COLOR);

            // Conecta o ponto anterior ao ponto atual para corrente
            int y1_current = mapValue(currentValues[x - 1], m_min, m_max);
            int y2_current = mapValue(current, m_min, m_max);
            graphSprite.drawLine(x - 1, GRAPH_HEIGHT -2- y1_current, x, GRAPH_HEIGHT -2- y2_current, CURRENT_COLOR);
        }
    }

    // Função para atualizar a escala do gráfico usando as diretivas max e min
    void updateScale(float voltage, float current)
    {
        // Atualiza o máximo e mínimo de tensão
        m_max = max(m_max, voltage);
        m_min = min(m_min, voltage);

        // Atualiza o máximo e mínimo de corrente
        m_max = max(m_max, current);
        m_min = min(m_min, current);
        if (m_min == m_max)
            m_max++;
    }

    // Função para mapear valores para a escala do gráfico
    int mapValue(float value, float min, float max)
    {
        if (min == max)
            return 0;                                                           // GRAPH_HEIGHT / 2; // Evita divisão por zero
        return (value - min) * (GRAPH_HEIGHT - (fontHeight + 2)) / (max - min); //fica com 3 pixels de folga em cima, emtao desloca 2 para ficar apenas 1 pixel de folga do texto
    }

    // Função para imprimir valores de tensão e corrente e seus limites no Serial
    void printSerialValues(int voltage, int current)
    {
        // Imprime valores de tensão e corrente atuais
        Serial.print("Tensão: ");
        Serial.print(voltage);
        Serial.print("V | Corrente: ");
        Serial.print(current);
        Serial.print("A");

        // Imprime limites visíveis de tensão
        Serial.print(" | Tensão - Mínimo: ");
        Serial.print(m_min);
        Serial.print("V, - Máximo: ");
        Serial.print(m_max);
        Serial.print("V");

        // Imprime limites visíveis de corrente
        Serial.print(" | Corrente - Mínimo: ");
        Serial.print(m_min);
        Serial.print("A, - Máximo: ");
        Serial.print(m_max);
        Serial.println("A");
    }
};
