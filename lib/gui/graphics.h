
#include <baseChannel.h>

#pragma once

TFT_eSprite graphSprite = TFT_eSprite(&display); // Sprite para evitar pisca-pisca
// Define constantes

int PLOT_INTERVAL = 100;        // Intervalo em milissegundos para plotar novos pontos
#define VOLTAGE_COLOR TFT_GREEN // Cor para a linha de tensão
#define CURRENT_COLOR TFT_CYAN  // Cor para a linha de corrente
#define LINHA1 1
#define LINHA2 GRAPH_HEIGHT + offset
#define LINHA3 LINHA2 + fontHeight
template <uint GRAPH_WIDTH>
class graphic
{

private:
    // Variáveis globais
    float voltageValues[GRAPH_WIDTH]; // Array para armazenar valores de tensão
    float currentValues[GRAPH_WIDTH]; // Array para armazenar valores de corrente
    // uint_fast8_t GRAPH_WIDTH; // Largura do gráfico
    u_long currentMillis, lastMillis;
    bool useInterval;
    /// distacia das linhas de vc e cc pros textos
    const uint8_t offset = 3;
    const uint8_t graticulasCount = 5;

protected:
    uint8_t GRAPH_HEIGHT; // Altura do gráfico
    uint8_t fontHeight;
    uint8_t textWidth;

public:
    NanoRect graphicRect;

    // Variáveis para manter o controle de máximo e mínimo
    float m_max; // Valor máximo de corrente
    float m_min; // Valor mínimo de corrente
    float m_maxAmper, m_minAmper;
    float m_maxVoltage, m_minVoltage;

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

    /** tempo para atualizar o grafico */
    void setPlotInteval(uint16_t interval)
    {
        PLOT_INTERVAL = interval;
    }

    /** atualiza o grafico com base no tempo ou por mudança nos vaalores */
    void setPlotInteval(bool usePlotInteval)
    {
        useInterval = usePlotInteval;
    }

    void begin(bool usePlotInteval = true)
    {
        // Configura o sprite com as dimensões do gráfico e o fundo preto

        fontHeight = graphSprite.fontHeight();
        textWidth = graphSprite.textWidth("0.000");
        GRAPH_HEIGHT = graphicRect.height();
        useInterval = usePlotInteval;

        graphSprite.setCursor(0, 0, TEXT_SMALL);
        graphSprite.createSprite(GRAPH_WIDTH, GRAPH_HEIGHT);
        graphSprite.fillSprite(BACKGROUND_COLOR);
        GRAPH_HEIGHT = (GRAPH_HEIGHT - fontHeight * 2 - offset); // nao remove a primeira linha pra economizar calculos
    //    PRINTLN(GRAPH_HEIGHT);
    //    PRINTLN(fontHeight);
    }

    void loop(float voltage, float current)
    {
        if (useInterval)
        {
            currentMillis = millis();

            if ((currentMillis - lastMillis) < PLOT_INTERVAL) // Aguarda o intervalo para próxima atualização
                return;

            lastMillis = currentMillis;
        }
        else
        {
            if ((voltageValues[GRAPH_WIDTH - 1] == voltage) & (currentValues[GRAPH_WIDTH - 1] == current))
                return;
        }

        // Atualiza gráfico e imprime valores no Serial
        updateGraph(voltage, current);
#ifdef DEBUG_GRAPHIC
        printSerialValues(voltage, current); // Chamada após atualização do gráfico
#endif
        //    delay(PLOT_INTERVAL);
    }

private:
    // Função para atualizar o gráfico
    void updateGraph(float voltage, float current)
    {
        // Desloca o gráfico para esquerda para fazer espaço para novos pontos
        shiftGraph();
        // Desenha a linha até o novo ponto no final do gráfico
        plotLine(GRAPH_WIDTH - 1, voltage, current);

        graphSprite.setCursor(2, LINHA1, TEXT_SMALL); // embaixo da linha da borda
        graphSprite.setTextColor(VOLTAGE_COLOR);

        graphSprite.print(voltage, 3);
        graphSprite.print(power_Titles[0]);

        graphSprite.setCursor(graphSprite.getCursorX() + 10, graphSprite.getCursorY());
        graphSprite.setTextColor(CURRENT_COLOR);

        graphSprite.print(current, 3);
        graphSprite.print(power_Titles[1]);

        graphSprite.setTextColor(CONTORNO_COLOR);
        graphSprite.setCursor(GRAPH_WIDTH - textWidth, graphSprite.getCursorY());
        graphSprite.print(m_max);
        //------------------------------------------------------------------

        graphSprite.setTextColor(VOLTAGE_COLOR);
        graphSprite.setCursor(2, LINHA2);
        graphSprite.print("min:");
        graphSprite.print(m_minVoltage, 3);
        graphSprite.setCursor(2, LINHA3);
        graphSprite.print("max:");
        graphSprite.print(m_maxVoltage, 3);

        graphSprite.setTextColor(CURRENT_COLOR);
        graphSprite.setCursor(graphSprite.getCursorX() + 3, LINHA2);
        graphSprite.print(m_minAmper, 3);
        graphSprite.setCursor(graphSprite.getCursorX() - textWidth, LINHA3);
        graphSprite.print(m_maxAmper, 3);

        graphSprite.setTextColor(CONTORNO_COLOR);
        graphSprite.setCursor(graphSprite.getCursorX() + 3, LINHA3);
        graphSprite.print("swp:");
        graphSprite.print((m_max - m_min) / graticulasCount, 3); // resolução do grafico
        graphSprite.print(power_Titles[0]);

        graphSprite.setTextColor(CONTORNO_COLOR);
        graphSprite.setCursor(GRAPH_WIDTH - textWidth, LINHA2);
        graphSprite.print(m_min);

        // Renderiza o sprite na tela em uma única operação
        graphSprite.pushSprite(graphicRect.p1.x, graphicRect.p1.y);
    }

    // Função para deslocar os pontos do gráfico para a esquerda
    void shiftGraph()
    {
        // Redefine os limites antes de recalculá-los com os valores visíveis
        m_max = m_maxVoltage = m_maxAmper = INT_MIN;
        m_min = m_minVoltage = m_minAmper = INT_MAX;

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
                             (GRAPH_HEIGHT + fontHeight * 2 + offset),
                             CONTORNO_COLOR);

        {
            size_t h1 = ((GRAPH_HEIGHT - fontHeight)) / graticulasCount;
            PRINTLN(h1);
            for (size_t i = 0; i <= graticulasCount; i++)
            {
                graphSprite.drawFastHLine(0, fontHeight + 1 + h1 * i, GRAPH_WIDTH, CONTORNO_COLOR);
            }

            h1 = GRAPH_WIDTH / graticulasCount;
            for (size_t i = 1; i <= graticulasCount; i++)
            {
                graphSprite.drawFastVLine(h1 * i, fontHeight + 1, (GRAPH_HEIGHT - fontHeight), CONTORNO_COLOR);
            }
        }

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
            graphSprite.drawLine(x - 1, GRAPH_HEIGHT - y1_voltage, x, GRAPH_HEIGHT - y2_voltage, VOLTAGE_COLOR);

            // Conecta o ponto anterior ao ponto atual para corrente
            int y1_current = mapValue(currentValues[x - 1], m_min, m_max);
            int y2_current = mapValue(current, m_min, m_max);
            graphSprite.drawLine(x - 1, GRAPH_HEIGHT - y1_current, x, GRAPH_HEIGHT - y2_current, CURRENT_COLOR);
        }
    }

    // Função para atualizar a escala do gráfico usando as diretivas max e min
    void updateScale(float voltage, float current)
    {
        // Atualiza o máximo e mínimo de tensão
        m_maxVoltage = max(m_maxVoltage, voltage);
        m_minVoltage = min(m_minVoltage, voltage);

        // Atualiza o máximo e mínimo de corrente
        m_maxAmper = max(m_maxAmper, current);
        m_minAmper = min(m_minAmper, current);

        m_max = max(m_max, voltage);
        m_min = min(m_min, voltage);

        m_max = max(m_max, current);
        m_min = min(m_min, current);
        if (m_min == m_max)
            m_max++;
    }

    // Função para mapear valores para a escala do gráfico
    int mapValue(float value, float min, float max)
    {
        if (min == max)
            return 0;                                                                  // GRAPH_HEIGHT / 2; // Evita divisão por zero
        /* subtrai 1 de offset, pois a linha fica encostada no texto,
         na parte de cima, mas fica dentro do texto embaixo,
         sendo assim a parte de cima fica com um pixel a mais ao usar o msm offset.
         tira um de offset ou soma um em  GRAPH_HEIGHT corrige o problema*/
        return (value - min) * (1 + GRAPH_HEIGHT - fontHeight - offset) / (max - min); 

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
