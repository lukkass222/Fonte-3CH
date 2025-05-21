//
//    FILE: channelHardwareControle.ino
//  AUTHOR: lukkass222
// PURPOSE: controle de hardware
//     URL:
//
//    NOTE:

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
namespace ChannelHardwareControle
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
#define DAC_V 0x60 // Endereço HEX para o DAC_V
#define DAC_I 0x61 // Endereço HEX para o DAC_I

#define DOWN_500K 3
#define DOWN_100K 2
#define DOWN_1K 1
#define DAC_ON 0
#define DAC_OFF DOWN_100K

    TCA9548 MP(0x70);

    class HardwareControle
    {

    private:
        MCP4725 Dac_I = MCP4725(DAC_I);
        MCP4725 Dac_V = MCP4725(DAC_V);
        ADS1115_WE adc = ADS1115_WE(ADS_ADDR);

        int_fast8_t ledOnPin;
        uint_fast8_t channel_id;

        float Dac_old_amper;
        float adc_amper;

        int16_t old_diferenca_dac = 0;
        float Dac_old_voltage;
        float adc_voltage;
        int16_t adc_raw_Result,
            old_adc_raw_result;
        int16_t old_dacV_raw_result;

        static constexpr uint8_t adc_voltage_Media_index = 3;
        int16_t adc_voltage_Media[adc_voltage_Media_index];
        uint8_t index_repeat_loopFed;
        uint8_t cv_index;

        bool isChannelOn;
        bool channelErro;

        //---------------------------------------------------------------------------------------------
        int16_t _midPoint;
        bool _suppresNoise = true;
        //---------------------------------------------------------------------------------------------
        u_long lastMillis;
        u_long temp_reset_Index = 0;
        u_long tempoAnteriorMah = 0;
        u_long tempoAnteriorMwh = 0;
        float accumulated_mAh = 0; // Capacidade acumulada em mAh
        float accumulated_mWh = 0;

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

        HardwareControle(const uint_fast8_t channel, const uint_fast8_t pinledOn = -1);
        ~HardwareControle();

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
        float getMah();

        /** calcular mwh */
        float getMwh();
    };

    HardwareControle::HardwareControle(const uint_fast8_t mux_porta, const uint_fast8_t pinledOn)
    {
        ledOnPin = pinledOn;
        channelErro = false;
        channel_id = mux_porta;
        Dac_old_voltage = Dac_old_amper = UINT8_MAX;
        Dac_V.setMaxVoltage(MAX_VOLTAGE);
        Dac_I.setMaxVoltage(MAX_CURRENT);

        index_repeat_loopFed = 0;
    }

    HardwareControle::~HardwareControle()
    {
    }

    bool HardwareControle::start()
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
            if (Dac_V.getValue() != 0)
            {
                Dac_V.setValue(0);
                Dac_V.writePowerDownMode(DAC_OFF, true);
                PRINT("\tDac_V foi programado");
            }
            Dac_old_voltage = Dac_V.getVoltage();
        }

        if (Dac_I.begin() == false)
        {
            PRINT("\tCould not find Dac_I ");
            channelErro = true;
        }
        else
        {
            if (Dac_I.getValue() != MCP4725_MAXVALUE)
            {
                Dac_I.writeDAC(MCP4725_MAXVALUE, true);

                PRINT("\tDac_I foi programado");
            }

            Dac_old_amper = MAX_CURRENT - Dac_I.getVoltage();
        }

        if (!adc.init())
        {
            PRINT("\tADS1115 not connected! ");
            channelErro = true;
        }
        else
        {
            adc.setConvRate(ADS1115_64_SPS);
            adc.setMeasureMode(ADS1115_SINGLE);
            ACS712_autoMidPointDC(50);
            PRINT("mid point acs712");
            PRINTLN(_midPoint);
        }

        PRINT("\n");
        return false;
    }

    void HardwareControle::setChannelOn(bool status)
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

            if (ledOnPin != -1)
                digitalWrite(ledOnPin, HIGH);

            accumulated_mAh = accumulated_mWh = 0; // resete a accumulated.
            tempoAnteriorMah = tempoAnteriorMwh = millis();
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
    bool HardwareControle::loadEeprom(uint_fast8_t index) // MOVER PARA ITERFACE
    {
        return false;
        EEPROM.get(GET_ADDR_CHANNEL_MEMORY(index), *m_channelFlags);

        if (m_channelFlags->isLoad != 1)
        {
            *m_channelFlags = channelFlags();
        }

        return false;
    }

    bool HardwareControle::isFalls()
    {
        return channelErro;
    }

    void HardwareControle::feedbackLoop(bool isCV)
    {
        if (!isChannelOn)
            return;

        u_long curMillis = millis();
        if (curMillis < lastMillis + 10)
        {
            //  return;
        }
        lastMillis = curMillis;

        MP.selectChannel(channel_id);

        if (isCV) // colocar na função set e mudar para setar a diferença ao invez de um valor absoluto
        {
            if (old_adc_raw_result == adc_raw_Result) // iginora se a diferença for a mesma pois provavelmente e uma leitura errada
                return;
            old_adc_raw_result = adc_raw_Result;    //atualiza aqui pq vem depois

            adc_raw_Result = round(adc_raw_Result * MCP4725_MAXVALUE / (adc.ADS1115_REG_FACTOR - 1));

            int16_t diferenca_dac = old_dacV_raw_result - adc_raw_Result;

            if (abs(diferenca_dac) < 1)
                return;

            if (old_diferenca_dac == diferenca_dac) // iginora se a diferença for a mesma pois provavelmente e uma leitura errada
                return;
            old_diferenca_dac = diferenca_dac;

            PRINT("LOOP");
            int16_t new_vol = Dac_V.getValue() + diferenca_dac;

            for (size_t i = adc_voltage_Media_index - 1; i > 0; i--)
            {
                adc_voltage_Media[i] = adc_voltage_Media[i - 1]; // desloca os valores antigos pro final do array
            }

            adc_voltage_Media[0] = new_vol;

            index_repeat_loopFed += 1;

            if (abs(diferenca_dac) < 5)
            {
                const uint8_t repeat_inicialize = 1 + adc_voltage_Media_index; // quantidade de vezes necessarias para iniciar o uso da media

                if (index_repeat_loopFed >= repeat_inicialize)
                {

                    if (index_repeat_loopFed == repeat_inicialize) // primeira inicialização
                        temp_reset_Index = curMillis;

                    if (curMillis > temp_reset_Index + 3000) // reseta o indece se passar mais de tres segundos.
                        index_repeat_loopFed = 0;

                    else
                    {
                        temp_reset_Index = curMillis;

                        new_vol = 0;

                        for (size_t i = 0; i < adc_voltage_Media_index; i++)
                        {
                            new_vol += adc_voltage_Media[i];
                        }

                        new_vol /= adc_voltage_Media_index;
                    }
                }
            }

            PRINT("\t Dac_old_voltage: ");
            Serial.print(Dac_V.getVoltage(), 3);
            PRINT("\t adc_voltage: ");
            Serial.print(adc_voltage, 3);
            PRINT("\t Dac_V.getValue: ");
            PRINT(Dac_V.getValue());
            PRINT("\t adc_raw_Result: ");
            PRINT(adc_raw_Result);

            PRINT("\t diferenca: ");
            PRINT(diferenca_dac);
            PRINT("\t new_vol: ");
            PRINT(new_vol);

            PRINT("\t index_repeat_loopFed: ");
            PRINT(index_repeat_loopFed);

            PRINT("\n");

            Dac_V.setValue(new_vol);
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

    float HardwareControle::ReadInVoltage()
    {
        return 220;
    }

    float HardwareControle::ReadInCurrent(uint16_t cycles)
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

    float HardwareControle::readOutVoltage()
    {
        MP.selectChannel(channel_id);
        adc.setVoltageRange_mV(ADS1115_RANGE_4096);

      //  adc_voltage = 0;

        adc_raw_Result = readChannel(ADS1115_COMP_0_GND);

        if (old_adc_raw_result == adc_raw_Result) // iginora se a diferença for a mesma pois provavelmente e uma leitura errada
                return adc_voltage;
          //  old_adc_raw_result = adc_raw_Result;  //atualiza em outra função

        // adc_voltage = (adc_raw_Result * MAX_VOLTAGE / (adc.ADS1115_REG_FACTOR - 1));

        float out[] = {0.0, 0.300, 0.600, 0.900, 3.00, 6.00, 9.00, 12.00, 15.00, 18.00, 21.00, 24.00, 27.00, 30.00};
        // float in[] = {0.0, 328.0, 655.0, 983.0, 3277, 6553, 9830, 13107, 16384, 19660, 22937, 26214, 29490, 32767};

        uint16_t read_filtered;
        uint16_t read_filtered2;
        uint16_t read_filtered3;
        static EMA<2> EMA_filter;
        static EMA<3> EMA_filter2;
        static EMA<3> EMA_filter3;

        read_filtered = EMA_filter(adc_raw_Result);
        read_filtered2 = EMA_filter2(adc_raw_Result);
        read_filtered3 = EMA_filter3(read_filtered);
        /*
                PRINT("readOutVoltage\t");
                PRINT(0);
                PRINT("\trawResult\t");
                PRINT(adc_raw_Result);

                PRINT("\tread_filtered\t");
                PRINT(read_filtered);

                PRINT("\tread_filtered2\t");
                PRINT(read_filtered2);

                PRINT("\tread_filtered3\t");
                PRINT(read_filtered3);

                PRINT("\n");
                */
        // adc_voltage = multiMap<float>(adc_raw_Result, in, out, 14);
        adc_voltage = multiMap<float>(read_filtered, m_channelFlags->IN_CV_FATOR, out, 14);

        return adc_voltage;
    }

    float HardwareControle::readOutCurrent()
    {
        if (!isChannelOn) // n le corrente se estiver desligado.
            return adc_amper = 0;

        MP.selectChannel(channel_id);
        adc.setVoltageRange_mV(ADS1115_RANGE_0512);
        adc_amper = 0;
        int16_t rawResult;
        uint8_t cycles = 1;

        for (size_t i = 0; i < cycles; i++)
        {
            rawResult = adc.ADS1115_REG_FACTOR - 1 - readChannel(ADS1115_COMP_3_GND);
            adc_amper += rawResult * (m_channelFlags->MAX_CC * m_channelFlags->CC_FATOR) / adc.ADS1115_REG_FACTOR;
            adc_amper -= m_channelFlags->MIN_CC;
            adc_amper = max(adc_amper, 0);
        }
        adc_amper = adc_amper / cycles;
        //   adc_amper = m_channelFlags->MAX_CC - adc_amper;
        uint16_t read_filtered;
        uint16_t read_filtered2;
        static EMA<2> EMA_filter;
        static EMA<3> EMA_filter2;
        /*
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
        /*
         PRINT("\tdac Value\t");
         PRINT(Dac_I.getValue());

         PRINT("\tDac_amp\t");
         Serial.print(Dac_old_amper, 3);

         PRINT("\n");
         */
        return adc_amper;
    }

    float HardwareControle::getMah()
    {
        u_long tempoAtual = millis();
        u_long intervalo = tempoAtual - tempoAnteriorMah; // Tempo decorrido em ms

        // Conversão de ms para horas e cálculo da capacidade
        accumulated_mAh += (adc_amper * (intervalo / 3600000.0)); // Milissegundos em uma hora = 1000ms/s×60s/min×60min/h.

        tempoAnteriorMah = tempoAtual; // Atualiza o tempo anterior

        // Imprime a capacidade acumulada
        //   PRINT("Capacidade acumulada (mAh): ");
        //   PRINTLN(accumulated_mAh);
        return accumulated_mAh;
    }

    float HardwareControle::getMwh()
    {
        u_long tempoAtual = millis();
        u_long intervalo = tempoAtual - tempoAnteriorMwh; // Tempo decorrido em ms

        // Atualiza a energia acumulada (em mWh)
        accumulated_mWh += (adc_voltage * adc_amper * (intervalo / 3600000.0)); // V * mA * h = mWh

        tempoAnteriorMwh = tempoAtual; // Atualiza o tempo anterior

        // Imprime a capacidade acumulada
        //   PRINT("Capacidade acumulada (mwh): ");
        //   PRINTLN(accumulated_mWh);
        return accumulated_mWh;
    }

    void HardwareControle::setVoltage(float value)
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
            old_dacV_raw_result = Dac_V.getValue();
            return;

            float diferenca_dac = value - adc_voltage;

            if (diferenca_dac > 0.005 || diferenca_dac < -0.005)
            {
                float new_vol = Dac_V.getVoltage() + diferenca_dac;
                PRINTLN("setVoltage");
                PRINT("\t Dac_old_voltage: ");
                PRINT(Dac_V.getVoltage());
                PRINT("\t adc_voltage: ");
                PRINT(adc_voltage);
                PRINT("\t diferenca: ");
                PRINT(diferenca_dac);

                PRINT("\t new_vol: ");
                PRINT(new_vol);

                PRINT("\t Dac_V.getValue: ");
                PRINT(Dac_V.getValue());

                PRINT("\n");

                Dac_V.setVoltage(new_vol);
            }
            else
            {
                Dac_old_voltage = value;
            }
        }
    }

    void HardwareControle::setCurrent(float value)
    {
        if (!isChannelOn)
            return;

        MP.selectChannel(channel_id);
        // uint16_t dacValue = (uint16_t)(value * 4095 / 30);
        if (value != Dac_old_amper)
        {
            PRINT("cc ");
            PRINTLN(value);
            Dac_I.setVoltage(MAX_CURRENT - value);
            Dac_old_amper = value;
        }
    }

    HardwareControle channal1(0x2, EN_CH1);
    HardwareControle channal2(0x4, EN_CH2);
    HardwareControle channal3(0x6, EN_CH3);

    HardwareControle *m_chArray[] = {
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

                float mah = m_chArray[i]->getMah();
                float mwh = m_chArray[i]->getMwh();

                m_chArray[i]->feedbackLoop(1);

                if (isFree)
                {
                    MainInterface::m_chArray[i]->outputValues.setVoltage(vol);
                    MainInterface::m_chArray[i]->outputValues.setCurrent(cur);

                    MainInterface::m_chArray[i]->outputValues.setMah(mah);
                    MainInterface::m_chArray[i]->outputValues.setMwh(mwh);

                    MainInterface::m_chArray[i]->inputValues.setVoltage(inVol);
                    MainInterface::m_chArray[i]->inputValues.setCurrent(inCur);
                }
            }
        }
    }
}
//  -- END OF FILE --
