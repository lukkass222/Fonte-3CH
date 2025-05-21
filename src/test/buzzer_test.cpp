#ifdef compile

// Inclusão de bibliotecas necessárias
#include <Arduino.h>

// Definições de constantes usando #define
#define BUZZER_PIN 26     // Pino do ESP32 conectado ao buzzer
#define DEFAULT_FREQUENCY 1000  // Frequência padrão do buzzer em Hz
#define DEFAULT_DURATION 500    // Duração padrão do som em ms

// Declarações de funções antes de serem chamadas
void tocarBuzzer(int frequency, int duration);
void configurarSerial();
void verificarComandoSerial();

// Configuração inicial
void setup() {
  // Configura o pino do buzzer como saída
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Inicializa a comunicação serial
  configurarSerial();
}

// Loop principal
void loop() {
  // Verifica se há comandos no Serial
  verificarComandoSerial();
}

// Função para configurar a comunicação serial
void configurarSerial() {
  Serial.begin(9600); // Inicializa a comunicação serial na velocidade de 115200
  Serial.println("Controle do buzzer iniciado!");
  Serial.println("Comandos disponíveis:");
  Serial.println("  f:<frequencia> - Define a frequência do som (em Hz).");
  Serial.println("  d:<duracao> - Define a duração do som (em ms).");
  Serial.println("  t - Toca o som com os valores definidos.");
}

// Função para tocar o buzzer
void tocarBuzzer(int frequency, int duration) {
  // Log dos valores utilizados
  Serial.print("Tocando buzzer: ");
  Serial.print("Frequência = ");
  Serial.print(frequency);
  Serial.print(" Hz, Duração = ");
  Serial.print(duration);
  Serial.println(" ms");
  
  // Gera o tom no pino do buzzer
  tone(BUZZER_PIN, frequency, duration);
  
  // Aguarda a duração do som para evitar sobreposição
  delay(duration);
  
  // Para de gerar o som
//  noTone(BUZZER_PIN);
}

// Função para verificar comandos recebidos pelo Serial
void verificarComandoSerial() {
  static int frequency = DEFAULT_FREQUENCY; // Armazena a frequência atual
  static int duration = DEFAULT_DURATION;  // Armazena a duração atual

  // Verifica se há dados disponíveis no Serial
  if (Serial.available()) {
    String comando = Serial.readStringUntil('\n'); // Lê o comando completo
    comando.trim(); // Remove espaços extras

    // Identifica o tipo de comando
    if (comando.startsWith("f:")) { 
      // Atualiza a frequência
      frequency = comando.substring(2).toInt();
      Serial.print("Frequência atualizada para: ");
      Serial.print(frequency);
      Serial.println(" Hz");
    } else if (comando.startsWith("d:")) {
      // Atualiza a duração
      duration = comando.substring(2).toInt();
      Serial.print("Duração atualizada para: ");
      Serial.print(duration);
      Serial.println(" ms");
    } else if (comando == "t") {
      // Toca o buzzer com os valores definidos
      tocarBuzzer(frequency, duration);
    } else {
      // Comando inválido
      Serial.println("Comando inválido. Use:");
      Serial.println("  f:<frequencia> para definir a frequência.");
      Serial.println("  d:<duracao> para definir a duração.");
      Serial.println("  t para tocar o som.");
    }
  }
}


#endif