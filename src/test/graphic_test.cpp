
#ifdef compile

#include <TFT_eSPI.h> // Biblioteca para manipulação do display TFT

TFT_eSPI tft = TFT_eSPI();                   // Cria objeto para o display
TFT_eSprite graphSprite = TFT_eSprite(&tft); // Sprite para evitar pisca-pisca
// Define constantes

#define GRAPH_HEIGHT 100           // Altura do gráfico
#define GRAPH_WIDTH 200            // Largura do gráfico
int PLOT_INTERVAL = 100;           // Intervalo em milissegundos para plotar novos pontos
#define VOLTAGE_COLOR TFT_GREEN    // Cor para a linha de tensão
#define CURRENT_COLOR TFT_CYAN     // Cor para a linha de corrente
#define BACKGROUND_COLOR TFT_DARKGREY // Cor de fundo

// Variáveis globais
int voltageValues[GRAPH_WIDTH]; // Array para armazenar valores de tensão
int currentValues[GRAPH_WIDTH]; // Array para armazenar valores de corrente
int plotIndex = 0;              // Índice do próximo ponto no gráfico

// Variáveis para manter o controle de máximo e mínimo
int maxVoltage = 0;       // Valor máximo de tensão
int minVoltage = INT_MAX; // Valor mínimo de tensão
int maxCurrent = 0;       // Valor máximo de corrente
int minCurrent = INT_MAX; // Valor mínimo de corrente

unsigned long previousMillis = 0; // Controla o tempo entre atualizações

// Prototipação das funções
void setup();
void loop();
void updateGraph(int voltage, int current);
void shiftGraph();
void plotLine(int x, int voltage, int current);
void printSerialValues(int voltage, int current);
void handleSerialInput();
void updateScale(int voltage, int current);
int mapValue(int value, int min, int max);

void setup()
{
    Serial.begin(9600);                                         // Inicializa comunicação serial
    tft.init();                                                 // Inicializa o display
    tft.setRotation(1);                                         // Ajusta orientação do display
    tft.fillScreen(0x00);                           // Preenche fundo da tela
    tft.drawRect(10, 10, GRAPH_WIDTH, GRAPH_HEIGHT, TFT_WHITE); // Moldura do gráfico

    // Configura o sprite com as dimensões do gráfico e o fundo preto
    graphSprite.createSprite(GRAPH_WIDTH, GRAPH_HEIGHT);
    graphSprite.fillSprite(BACKGROUND_COLOR);

    // Inicializa arrays com valores zeros
    for (int i = 0; i < GRAPH_WIDTH; i++)
    {
        voltageValues[i] = 0;
        currentValues[i] = 0;
    }
}

int voltage = 30;
int current = 20;

void loop()
{
    // Simula leitura de tensão e corrente (valores aleatórios para testes)
    voltage += random(-1, 2); // Ajustar intervalo para simulação de voltagem
    current = voltage - 10;   //+= random(-1, 2); // Ajustar intervalo para simulação de corrente

    // Atualiza gráfico e imprime valores no Serial
    updateGraph(voltage, current);
    printSerialValues(voltage, current); // Chamada após atualização do gráfico

    // Trata comandos recebidos via Serial
    handleSerialInput();

    delay(PLOT_INTERVAL); // Aguarda o intervalo para próxima atualização
}

// Função para atualizar o gráfico
void updateGraph(int voltage, int current)
{
    // Atualiza a escala baseada nos novos valores de tensão e corrente
    //  updateScale(voltage, current);
    // Desloca o gráfico para esquerda para fazer espaço para novos pontos
    shiftGraph();
    // Desenha a linha até o novo ponto no final do gráfico
    plotLine(GRAPH_WIDTH - 1, voltage, current);

    // Renderiza o sprite na tela em uma única operação
    graphSprite.pushSprite(10, 10);
}

// Função para deslocar os pontos do gráfico para a esquerda
void shiftGraph()
{

    // Redefine os limites antes de recalculá-los com os valores visíveis
    maxVoltage = INT_MIN;
    minVoltage = INT_MAX;
    maxCurrent = INT_MIN;
    minCurrent = INT_MAX;

    for (int x = 1; x < GRAPH_WIDTH; x++)
    {
        // Atualiza arrays com valores deslocados
        voltageValues[x - 1] = voltageValues[x];
        currentValues[x - 1] = currentValues[x];

        // Atualiza os limites de escala com base nos valores visíveis
        updateScale(voltageValues[x - 1], currentValues[x - 1]);
    }

    graphSprite.fillSprite(BACKGROUND_COLOR); // Limpa o gráfico

    for (int x = 1; x < GRAPH_WIDTH; x++)
        plotLine(x - 1, voltageValues[x - 1], currentValues[x - 1]); // Desenha as linhas deslocadas
}

// Função para desenhar linhas conectando pontos no gráfico
void plotLine(int x, int voltage, int current)
{
    // Salva valores no final do array
    voltageValues[x] = voltage;
    currentValues[x] = current;

    // Conecta o ponto anterior ao ponto atual para tensão
    if (x > 0)
    {
        int y1_voltage = mapValue(voltageValues[x - 1], minVoltage, maxVoltage);
        int y2_voltage = mapValue(voltage, minVoltage, maxVoltage);
        graphSprite.drawLine(x - 1, GRAPH_HEIGHT - y1_voltage, x, GRAPH_HEIGHT - y2_voltage, VOLTAGE_COLOR);

        // Conecta o ponto anterior ao ponto atual para corrente
        int y1_current = mapValue(currentValues[x - 1], minCurrent, maxCurrent);
        int y2_current = mapValue(current, minCurrent, maxCurrent);
        graphSprite.drawLine(x -1, GRAPH_HEIGHT - y1_current, x, GRAPH_HEIGHT - y2_current, CURRENT_COLOR);
    }
}

// Função para atualizar a escala do gráfico usando as diretivas max e min
void updateScale(int voltage, int current)
{
    // Atualiza o máximo e mínimo de tensão
    maxVoltage = max(maxVoltage, voltage);
    minVoltage = min(minVoltage, voltage);
    if (minVoltage == maxVoltage)
        maxVoltage++;

    // Atualiza o máximo e mínimo de corrente
    maxCurrent = max(maxCurrent, current);
    minCurrent = min(minCurrent, current);
    if (minCurrent == maxCurrent)
        maxCurrent++;

    // iguala as duas eacalas
    if (minCurrent < minVoltage)
        minVoltage = minCurrent;
    else
        minCurrent = minVoltage;

    if (maxCurrent > maxVoltage)
        maxVoltage = maxCurrent;
    else
        maxCurrent = maxVoltage;
}

// Função para mapear valores para a escala do gráfico
int mapValue(int value, int min, int max)
{
    if (min == max)
        return 0; // GRAPH_HEIGHT / 2; // Evita divisão por zero
    return (value - min) * GRAPH_HEIGHT / (max - min);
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
    Serial.print(minVoltage);
    Serial.print("V, - Máximo: ");
    Serial.print(maxVoltage);
    Serial.print("V");

    // Imprime limites visíveis de corrente
    Serial.print(" | Corrente - Mínimo: ");
    Serial.print(minCurrent);
    Serial.print("A, - Máximo: ");
    Serial.print(maxCurrent);
    Serial.println("A");
}

// Função para manipular entradas via Serial
void handleSerialInput()
{
    if (Serial.available() > 0)
    {
        String input = Serial.readString();
        input.trim();

        if (input == "r")
        {
            // Comando para resetar o gráfico
            for (int i = 0; i < GRAPH_WIDTH; i++)
            {
                voltageValues[i] = GRAPH_HEIGHT / 2;
                currentValues[i] = GRAPH_HEIGHT / 2;
            }
            maxVoltage = 0;
            minVoltage = INT_MAX;
            maxCurrent = 0;
            minCurrent = INT_MAX;
            tft.fillScreen(BACKGROUND_COLOR);
            tft.drawRect(10, 10, GRAPH_WIDTH, GRAPH_HEIGHT, TFT_WHITE);
            Serial.println("Gráfico resetado.");
        }
        else if (input.startsWith("i"))
        {
            // Comando para mudar o intervalo de plotagem
            int newInterval = input.substring(1).toInt();
            if (newInterval > 0)
            {
                PLOT_INTERVAL = newInterval;
                Serial.print("Intervalo de plotagem alterado para: ");
                Serial.println(PLOT_INTERVAL);
            }
        }
        else
        {
            Serial.println("Comando desconhecido.");
        }
    }
}

#endif