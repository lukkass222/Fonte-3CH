//
//    FILE: TCA9548_search_device.ino
//  AUTHOR: Rob Tillaart
// PURPOSE: demo TCA9548 I2C multiplexer
//     URL: https://github.com/RobTillaart/TCA9548
//
//    NOTE: since 0.3.0 a find function is added.

#include <TCA9548.h>
#include <MCP4725.h>
#include <ADS1115_WE.h>
// #include "ACS712.h"
#include <MultiMap.h>
#include <EMA.h>

#include "globalFlags.h"
#include "interfaceLoop.h"

#pragma once
/**
 * controla a parte de hardware da fonte lendo e definindo os pinos.
 */
namespace channelCheck
{
#ifndef EN_CH1
#define EN_CH1 -1
#endif

#ifndef EN_CH2
#define EN_CH2 -1
#endif

#ifndef EN_CH3
#define EN_CH3 -1
#endif

#define ADS_ADDR 0x48
#define DAC_V 0x60 // Endereço HEX para o DAC_V do canal 1
#define DAC_I 0x61 // Endereço HEX para o DAC_I do canal 1

#define DOWN_500K 3
#define DOWN_100K 2
#define DOWN_1K 1
#define DAC_ON 0
#define DAC_OFF DOWN_100K

    TCA9548 MP(0x70);

    class portSelect
    {

    private:
        MCP4725 Dac_I = MCP4725(DAC_I);
        MCP4725 Dac_V = MCP4725(DAC_V);
        ADS1115_WE adc = ADS1115_WE(ADS_ADDR);

        int_fast8_t ledOnPin;
        uint_fast8_t channel_id;
        float Dac_old_voltage;
        float Dac_old_amper;
        float adc_amper;
        float adc_voltage;
        uint8_t cv_index;

        bool isChannelOn;
        bool channelErro;

        //---------------------------------------------------------------------------------------------
        int16_t _midPoint;
        bool _suppresNoise = true;
        //---------------------------------------------------------------------------------------------
        u_long lastMillis;
        unsigned long tempoAnterior = 0;
        float capacidade = 0.0; // Capacidade acumulada em mAh

        int16_t readChannel(ADS1115_MUX channel)
        {
            adc.setCompareChannels(channel);
            adc.startSingleMeasurement();
            while (adc.isBusy())
            {
                xDelay(1);
            }

            return adc.getRawResult();
            //    return adc.getResultWithRange(-(adc.ADS1115_REG_FACTOR), adc.ADS1115_REG_FACTOR, 30000);
            //    return adc.getResult_V(); // alternative: getResult_mV for Millivolt
        }

        int16_t readChannel(ADS1115_MUX channel, uint8_t cycles)
        {
            uint64_t total = 0;
            for (uint8_t i = 0; i < cycles; i++)
            {
                total += readChannel(channel);
            }

            return (total /*+ (cycles >> 1)*/) / cycles; //  rounding.

            //    return adc.getResultWithRange(-(adc.ADS1115_REG_FACTOR), adc.ADS1115_REG_FACTOR, 30000);
            //    return adc.getResult_V(); // alternative: getResult_mV for Millivolt
        }

        int16_t ACS712_autoMidPointDC(uint16_t cycles)
        {
            MP.selectChannel(channel_id);
            adc.setVoltageRange_mV(ADS1115_RANGE_4096);
            if (cycles == 0)
                cycles = 1;

            uint32_t total = 0;
            for (uint16_t i = 0; i < cycles; i++)
            {
                total += readChannel(ADS1115_COMP_3_GND);
            }
            _midPoint = (total + (cycles >> 1)) / cycles; //  rounding.

            return _midPoint;
        }

    public:
        channelFlags *m_channelFlags;

        portSelect(const uint_fast8_t channel, const uint_fast8_t pinledOn = -1);
        ~portSelect();

        /**
         * LIGA OU DESLIGA OS DACs
         */
        void setChannelOn(bool status);

        /**
         * INICIA A
         * @m_channellFlags
         */
        bool loadEeprom(uint_fast8_t i);
        /// @brief INICIALIZA OS MODULOS I2C
        /// @return N USADO
        bool start();

        /**
         * @return RETORNA SE OUVE ERRO AO INICIALIZAR OS MODULOS I2C
         */
        bool isFalls();

        void feedbackLoop(bool isCV);

        float ReadInVoltage();
        float ReadInCurrent(uint16_t cycles = 1);
        /**
         * LE O CANAL 0 DO ADC
         * @return RETORNA O VALOR EM VOLTS
         */
        float readOutVoltage();
        /**
         * LE O CANAL 1 DO ADC
         * @return RETORNA O VALOR EM AMPER
         */
        float readOutCurrent();
        /**
         * ESCREVE O VALOR EM VOLTS NO DAC_V
         */
        void setVoltage(float value);
        /**
         * ESCREVE O VALOR EM AMPER NO DAC_I
         */
        void setCurrent(float value);

        /** calcular mah */
        float calcularCapacidade()
        {
            u_long tempoAtual = millis();
            u_long intervalo = tempoAtual - tempoAnterior; // Tempo decorrido em ms

            // Conversão de ms para horas e cálculo da capacidade
            capacidade += (adc_amper * (intervalo / 3600000.0));
            tempoAnterior = tempoAtual; // Atualiza o tempo anterior

            // Imprime a capacidade acumulada
            //   PRINT("Capacidade acumulada (mAh): ");
            //   PRINTLN(capacidade);

            return capacidade;
        }
    };

    portSelect::portSelect(const uint_fast8_t mux_porta, const uint_fast8_t pinledOn)
    {
        ledOnPin = pinledOn;
        channelErro = false;
        channel_id = mux_porta;
        Dac_old_voltage = Dac_old_amper = UINT8_MAX;
        Dac_V.setMaxVoltage(MAX_VOLTAGE);
        Dac_I.setMaxVoltage(MAX_CURRENT);
    }

    portSelect::~portSelect()
    {
    }

    bool portSelect::start()
    {
        if (ledOnPin != -1)
        {
            pinMode(ledOnPin, OUTPUT);
            digitalWrite(ledOnPin, LOW);
        }

        MP.enableChannel(channel_id);
        xDelay(100);
        MP.selectChannel(channel_id);

        PRINTLN("");
        PRINT("channal\t");
        PRINT(channel_id);

        if (Dac_V.begin() == false)
        {
            PRINT("\tCould not find Dac_V");
            channelErro = true;
        }
        else
        {
            Dac_old_voltage = Dac_V.getVoltage();
            Dac_V.writePowerDownMode(DAC_OFF);
        }

        if (Dac_I.begin() == false)
        {
            PRINT("\tCould not find Dac_I ");
            channelErro = true;
        }
        else
        {
            Dac_old_amper = Dac_I.getVoltage();
            Dac_I.writePowerDownMode(DAC_OFF);
        }

        if (!adc.init())
        {
            PRINT("\tADS1115 not connected! ");
            channelErro = true;
        }
        else
        {
            adc.setConvRate(ADS1115_128_SPS);
            adc.setMeasureMode(ADS1115_SINGLE);
            ACS712_autoMidPointDC(50);
            PRINT("mid point acs712");
            PRINTLN(_midPoint);
        }

        PRINT("\n");
        return false;
    }

    void portSelect::setChannelOn(bool status)
    {
        if (isChannelOn == status)
            return;

        MP.selectChannel(channel_id);

        PRINT(" Channel On ");
        PRINTLN(status);

        isChannelOn = status;

        if (isChannelOn)
        {
            if (Dac_V.readPowerDownModeDAC() != DAC_ON)
            {
                Dac_V.writePowerDownMode(DAC_ON); // liga o dac
                Dac_I.writePowerDownMode(DAC_ON);
            }

            capacidade = 0; // resete a capacidade.

            if (ledOnPin != -1)
                digitalWrite(ledOnPin, HIGH);
        }
        else
        {
            if (Dac_V.readPowerDownModeDAC() == DAC_ON)
            {
                Dac_V.writePowerDownMode(DAC_OFF);
                Dac_I.writePowerDownMode(DAC_OFF);
            }

            if (ledOnPin != -1)
                digitalWrite(ledOnPin, LOW);
        }
    }
    //@TODO
    bool portSelect::loadEeprom(uint_fast8_t index) // MOVER PARA ITERFACE
    {
        EEPROM.get(GET_ADDR_CHANNEL_MEMORY(index), *m_channelFlags);

        if (m_channelFlags->isLoad != 1)
        {
            *m_channelFlags = channelFlags();
        }

        return false;
    }

    bool portSelect::isFalls()
    {
        return channelErro;
    }

    void portSelect::feedbackLoop(bool isCV)
    {
        MP.selectChannel(channel_id);

        if (isCV)
        {
            if (adc_voltage < Dac_old_voltage - 0.004)
            {
                Dac_V.setValue(Dac_V.getValue() + 1);
            }
            else if (adc_voltage > Dac_old_voltage + 0.004)
                Dac_V.setValue(Dac_V.getValue() - 1);
        }
        else
        {
            if (adc_amper < Dac_old_amper - 0.004)
            {
                //     Dac_I.setValue(Dac_I.getValue() + 1);
            }
            else if (adc_amper > Dac_old_amper + 0.004)
            {
                //       Dac_I.setValue(Dac_I.getValue() - 1);
            }
        }
    }

    float portSelect::ReadInVoltage()
    {
        return 220;
    }

    float portSelect::ReadInCurrent(uint16_t cycles)
    {
        MP.selectChannel(channel_id);
        adc.setVoltageRange_mV(ADS1115_RANGE_4096);

        //  read at least twice to stabilize the ADC
        //    readChannel(ADS1115_COMP_3_GND);

        if (cycles == 0)
            cycles = 1;

        float sum = 0;
        for (uint16_t i = 0; i < cycles; i++)
        {
            int16_t value = readChannel(ADS1115_COMP_3_GND);
            if (_suppresNoise) //  average 2 samples.
            {
                value = (value + readChannel(ADS1115_COMP_3_GND)) / 2;
            }
            /*
            //  for RTOS
            if ((i & 0x0001) == 0x0001) //  every 2nd iteration
            {
                yield();
            }
            */
            sum += (value - _midPoint);
            /*
                        PRINT("Channel 3\t");
                        PRINT(value);
            */
        }

        double _mVperStep = m_channelFlags->MAX_ADC_VOLTS / adc.ADS1115_REG_FACTOR; //  1x 1000.0 for V -> mV
        double _mAPerStep = _mVperStep / m_channelFlags->mVperAmp;
        float mA = sum * _mAPerStep;
        /*
                PRINT("|\t");
                PRINT(sum);
                PRINT("|\t");
                PRINT(_mVperStep);
                PRINT("|\t");
                PRINT(_mAPerStep);
                PRINT("\n");
        */
        if (cycles > 1)
            mA /= cycles;

        return mA;
    }

    float portSelect::readOutVoltage()
    {
        MP.selectChannel(channel_id);
        adc.setVoltageRange_mV(ADS1115_RANGE_4096);

        uint8_t cycles = 5;
        adc_voltage = 0;
        for (size_t i = 0; i < cycles; i++)
        {
            int16_t rawResult = readChannel(ADS1115_COMP_0_GND);
            adc_voltage += (rawResult * 1.0000 / (adc.ADS1115_REG_FACTOR - 1));
        }

        adc_voltage = (adc_voltage) / cycles;
        float out[] = {0, 0.300, 0.600, 0.900, 3.0, 6, 9, 12, 15, 18, 21, 24, 27, 30};
        // float in[] = {0.0, 0.0101, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1};
        adc_voltage = multiMap<float>(adc_voltage, m_channelFlags->IN_CV_FATOR, out, 14);
        // adc_voltage = rawResult * (3.224 / adc.ADS1115_REG_FACTOR);

        //   PRINT("\tvolt diferenca\t");
        //    float vol = Dac_old_voltage - adc_voltage;
        //   Serial.print(vol, 4);

        //    adc_voltage = rawResult * ((m_channelFlags->MAX_CV * m_channelFlags->CV_FATOR[cv_index]) / adc.ADS1115_REG_FACTOR);
        //    adc_voltage -= ((adc_amper) * (maxVoltInChunt) / (m_channelFlags->MAX_CC * m_channelFlags->CC_FATOR)); // CONTABILIZA A QUEDA NO SHUNT
        //  adc_voltage -= m_channelFlags->MIN_CV;
        adc_voltage = max(adc_voltage, 0);

        return adc_voltage;
    }

    float portSelect::readOutCurrent()
    {
        if (!isChannelOn) // n le corrente se estiver desligado.
            return adc_amper = 0;

        MP.selectChannel(channel_id);
        adc.setVoltageRange_mV(ADS1115_RANGE_0512);
        adc_amper = 0;
        int16_t rawResult;
        uint8_t cycles = 5;

        for (size_t i = 0; i < cycles; i++)
        {
            rawResult = readChannel(ADS1115_COMP_3_GND);
            adc_amper += rawResult * (m_channelFlags->MAX_CC * m_channelFlags->CC_FATOR) / adc.ADS1115_REG_FACTOR;
            adc_amper -= m_channelFlags->MIN_CC;
            adc_amper = max(adc_amper, 0);
        }
        adc_amper = adc_amper / cycles;
        uint16_t read_filtered;
        uint16_t read_filtered2;
        static EMA<2> EMA_filter;
        static EMA<3> EMA_filter2;
        PRINT("rawResult\t");
        PRINT(rawResult);

        read_filtered = EMA_filter(rawResult);
        PRINT("\tread_filtered\t");
        PRINT(read_filtered);

        read_filtered2 = EMA_filter2(read_filtered);
        PRINT("\tread_filtered2\t");
        PRINT(read_filtered2);
        /*
                PRINT("\tadc_porcent\t");
                adc_amper = (rawResult * 1.0000 / (adc.ADS1115_REG_FACTOR - 1));
                Serial.print(adc_amper, 5);
        */
        PRINT("\tdac Value\t");
        PRINT(Dac_I.getValue());

        PRINT("\tDac_amp\t");
        Serial.print(Dac_old_amper, 3);

        PRINT("\n");
        return adc_amper;
    }

    void portSelect::setVoltage(float value)
    {
        if (!isChannelOn)
            return;

        MP.selectChannel(channel_id);
        // uint16_t dacValue = (uint16_t)(value * 4095 / 30);
        if (value != Dac_old_voltage)
        {
#ifdef USEDEBUG
            PRINT("cv ");
            Serial.print(value, 6);
            PRINT(" old ");
            Serial.println(Dac_V.getVoltage(), 6);
#endif
            Dac_V.setVoltage(value);
            Dac_old_voltage = value;
        }

        u_long curMillis = millis();
        if (curMillis > lastMillis + 100)
        {
            lastMillis = curMillis;

            // Dac_V.setVoltage(vol + Dac_old_voltage);

            //    feedbackLoop(1);
        }
    }

    void portSelect::setCurrent(float value)
    {
        if (!isChannelOn)
            return;

        MP.selectChannel(channel_id);
        // uint16_t dacValue = (uint16_t)(value * 4095 / 30);
        if (value != Dac_old_amper)
        {
            PRINT("cc ");
            PRINTLN(value);
            Dac_I.setVoltage(value);
            Dac_old_amper = value;
        }
    }

    portSelect channal1(0x2, EN_CH1);
    portSelect channal2(0x4, EN_CH2);
    portSelect channal3(0x6, EN_CH3);

    portSelect *m_chArray[] = {
        &channal1,
        &channal2,
        &channal3,
    };

    void setup()
    {
        PRINTLN(__FILE__);
        PRINT("TCA9548_LIB_VERSION: ");
        PRINTLN(TCA9548_LIB_VERSION);
        PRINTLN();

        Wire.begin();

        if (MP.begin() == false)
        {
            PRINTLN("Could not connect to TCA9548 multiplexer.");
        }

        MP.disableAllChannels();
        xDelay(100);

        for (int_fast8_t i = 0; i < CHANNEL_COUNT; i++)
        {
            m_chArray[i]->m_channelFlags = &MainInterface::m_chArray[i]->m_channellFlags;
            m_chArray[i]->start();
            m_chArray[i]->loadEeprom(i);
        }
    }

    void loop()
    {
        for (int i = 0; i < CHANNEL_COUNT; i++)
        {
            if (!m_chArray[i]->isFalls())
            {
                //      PRINT("\n");
                m_chArray[i]->setChannelOn(MainInterface::m_chArray[i]->isPower());
                m_chArray[i]->setVoltage(MainInterface::m_chArray[i]->m_memoryFlags.DEFINED_CV);
                m_chArray[i]->setCurrent(MainInterface::m_chArray[i]->m_memoryFlags.DEFINED_CC);

                float vol = m_chArray[i]->readOutVoltage();
                float cur = m_chArray[i]->readOutCurrent();

                float inVol = m_chArray[i]->ReadInVoltage();
                float inCur = m_chArray[i]->ReadInCurrent();

                float mah = m_chArray[i]->calcularCapacidade();

                if (isFree)
                {
                    MainInterface::m_chArray[i]->outputValues.setVoltage(vol);
                    MainInterface::m_chArray[i]->outputValues.setCurrent(cur);

                    MainInterface::m_chArray[i]->inputValues.setVoltage(inVol);
                    MainInterface::m_chArray[i]->inputValues.setCurrent(inCur);

                    MainInterface::m_chArray[i]->m_capacidade = mah;
                }
            }
        }
    }
}
//  -- END OF FILE --
