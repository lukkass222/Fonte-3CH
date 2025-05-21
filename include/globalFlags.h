
// #include <Arduino.h>

#pragma once

#define NOINLINE __attribute__((noinline))

#ifndef lcd_gfx_array_length
#define lcd_gfx_array_length(array) ((sizeof(array)) / (sizeof(array[0])))
#endif

#ifndef min
/** Macros returning minimum of 2 numbers */
#define min(a, b) ((a) < (b) ? (a) : (b))
#endif

#ifndef max
/** Macros returning maximum of 2 numbers */
#define max(a, b) ((a) > (b) ? (a) : (b))
#endif

#define CHANNEL_COUNT 3
#define maxVoltInChunt 0.5
#define MAX_VOLTAGE 30.0
#define MAX_CURRENT 20
// FILTRAR RUIDOS
#define RUIDO_VOLTAGE 0.045
#define RUIDO_CURRENT 0.026

#define MAX_WATTS 150

#ifdef USEDEBUG
#define PRINTLN(T) (Serial.print(__FILE__) + Serial.print(": ") + Serial.println(T))
#define PRINT(T) (Serial.print(T))
#else
#define PRINTLN(T)
#define PRINT(T)
#endif

#define xDelay(ms) vTaskDelay(ms / portTICK_PERIOD_MS) // delay para o thread

typedef enum : uint8_t
{
    CV = 0,
    CC = 1,
    BAT = 2,

} CORENT_MODE;

typedef struct globalFlags // um para todos os canais
{
    byte isLoad = 1;

    // BUZZER CONFIGS
    int frequency = 5000;
    int duration = 50;
    //

} globalFlags;

globalFlags currentGlobalFlags;

#ifndef GET_ADDR_GLOBAL_MEMORY
#define GET_ADDR_GLOBAL_MEMORY (0) // ID da memoriaa na eeprom
#endif

void loadGlobalFlags()
{
    EEPROM.get(GET_ADDR_GLOBAL_MEMORY, currentGlobalFlags);

    if (currentGlobalFlags.isLoad != 1)
    {
        currentGlobalFlags = globalFlags();
    }
}

typedef struct channelFlags // um para cada canal
{
    float MAX_ADC_VOLTS = 4.096;
    float mVperAmp = 0.185;

    float MAX_CC = MAX_CURRENT; // maxima corrente do canal selecionado
    float MIN_CC = RUIDO_CURRENT;
    float CC_FATOR = 1;

    float MAX_CV = MAX_VOLTAGE;   // MAXIMA VOLTAGEM DO CH SELECIONADO
    float MIN_CV = RUIDO_VOLTAGE; // PARA N LER RUIDO
    float IN_CV_FATOR[14] = {0.0, 328.0, 655.0, 983.0, 3277, 6553, 9830, 13107, 16384, 19660, 22937, 26214, 29490, 32767};

    byte isLoad = 1;

} channelFlags;

channelFlags *currentChannelflags; // flags do ch selecionado

#ifndef GET_ADDR_CHANNEL_MEMORY
#define GET_ADDR_CHANNEL_MEMORY(CH) ((1 + sizeof(channelFlags) * CH) + (1 + sizeof(globalFlags))) // fica depois da globalFlags
#endif

typedef struct memoryFlags // varios para cada canal
{
    CORENT_MODE CorrentMode;
    float DEFINED_CC = 0;          // maxima corrente do canal selecionado
    float DEFINED_CV = 0;          // MAXIMA VOLTAGEM DO CH SELECIONADO
    float DEFINED_BATCC = 1;       // CORRENTE DE CARGA DA BATERIA
    float DEFINED_BATCV = 4.2;     // TENSÃO DE CARGA DA BATERIA
    float DEFINED_BATCCOFF = 0.05; // CORRENTE DE CARGA FINAL DA BATERIA

} memoryFlags;

memoryFlags *currentMemoryflags; // memorias salvas

typedef struct DisplayValues
{

public:
    void setVoltage(float value)
    {
        V = value; // - ((*I) * (maxVoltInChunt ) / (maxCC));
    }

    void setCurrent(float value)
    {
        I = value;
    }

    float getVoltage()
    {
        return V;
    }

    float getCurrent()
    {
        return I;
    }

    float getWatts()
    {
        return (I) * (V);
    }

    void setMah(float value)
    {
        mah = value;
    }

    void setMwh(float value)
    {
        mwh = value;
    }

    float getMah(){
        return mah;
    }

    float getMwh()
    {
        return mwh;
    }

private:
    /** v voltagem*/
    float V;
    float I;
    float mah;
    float mwh;

} DisplayValues;

DisplayValues *currentOutputValues;
DisplayValues *currentinputValues;

bool *CH_ON; // INDICA SE O CH SELECIONADO ESTA LIGADO

static bool isFree = 1;

static void look()
{
    while (!isFree)
        ;
    isFree = false;
}

static void unlook()
{
    isFree = true;
}

/*
SemaphoreHandle_t mutex;      // Declara o mutex
SemaphoreHandle_t semaforo;
SemaphoreHandle_t i2cSemaphore;

bool lockVariable(){
   return xSemaphoreTake(semaforo, portMAX_DELAY);
}

// give back the semaphore.
bool unlockVariable(){
   return xSemaphoreGive(semaforo);
}
*/