//
//    FILE: TCA9548_search_device.ino
//  AUTHOR: Rob Tillaart
// PURPOSE: demo TCA9548 I2C multiplexer
//     URL: https://github.com/RobTillaart/TCA9548
//
//    NOTE: since 0.3.0 a find function is added.

#include "TCA9548.h"
#include "MCP4725.h"
#include "ADS1115_WE.h"
#include "ACS712.h"

#include <globalFlags.h>
#include <interfaceLoop.h>

#pragma once

namespace channelCheck
{

#define ADS_ADDR 0x48
#define DAC_V 0x60 // Endereço HEX para o DAC_V do canal 1
#define DAC_I 0x61 // Endereço HEX para o DAC_I do canal 1

#define DOWN_500K 3
#define DOWN_100K 2
#define DOWN_1K 1
#define DOWN_ON 0
#define DAC_OFF DOWN_100K

    TCA9548 MP(0x70);

    class portSelect
    {

    private:
        MCP4725 Dac_I = MCP4725(DAC_I);
        MCP4725 Dac_V = MCP4725(DAC_V);
        ADS1115_WE adc = ADS1115_WE(ADS_ADDR);

        uint_fast8_t channel_id;
        float Dac_voltage;
        float Dac_current;
        float adc_current;
        float adc_voltage;

        bool isChannelOn;
        bool channelErro;

        //---------------------------------------------------------------------------------------------
        int16_t _midPoint;
        bool _suppresNoise = true;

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

        ACS712 ACS = ACS712(4, 5.0, 1023, 100);
        uint16_t readChannel_03() { return readChannel(ADS1115_COMP_3_GND); }

        portSelect(const uint_fast8_t channel);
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
    };

    portSelect::portSelect(const uint_fast8_t mux_porta)
    {
        channelErro = false;
        channel_id = mux_porta;
        Dac_voltage = Dac_current = UINT8_MAX;
        Dac_V.setMaxVoltage(30);
        Dac_I.setMaxVoltage(20);
    }

    portSelect::~portSelect()
    {
    }

    bool portSelect::start()
    {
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
            Dac_voltage = Dac_V.getVoltage();
            Dac_V.writePowerDownMode(DAC_OFF);
        }

        if (Dac_I.begin() == false)
        {
            PRINT("\tCould not find Dac_I ");
            channelErro = true;
        }
        else
        {
            Dac_current = Dac_I.getVoltage();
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
            if (Dac_V.readPowerDownModeDAC() != DOWN_ON)
            {
                Dac_V.writePowerDownMode(DOWN_ON); // liga o dac
                Dac_I.writePowerDownMode(DOWN_ON);
            }
        }
        else
        {
            if (Dac_V.readPowerDownModeDAC() == DOWN_ON)
            {
                Dac_V.writePowerDownMode(DAC_OFF);
                Dac_I.writePowerDownMode(DAC_OFF);
            }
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

    bool portSelect::isFalls() // vamos fazer um dalay aqui
    {
        return channelErro;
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
        int16_t rawResult = readChannel(ADS1115_COMP_0_GND);
        adc_voltage = rawResult * ((m_channelFlags->MAX_CV * m_channelFlags->CV_FATOR) / adc.ADS1115_REG_FACTOR);
        adc_voltage -= ((adc_current) * (maxVoltInChunt) / (m_channelFlags->MAX_CC)); // CONTABILIZA A QUEDA NO SHUNT
        adc_voltage -= m_channelFlags->MIN_CV;
        return adc_voltage;
    }

    float portSelect::readOutCurrent()
    {
        MP.selectChannel(channel_id);

        adc.setVoltageRange_mV(ADS1115_RANGE_0512);
        int16_t rawResult = readChannel(ADS1115_COMP_1_GND);
        adc_current = rawResult * ((m_channelFlags->MAX_CC * m_channelFlags->CC_FATOR) / adc.ADS1115_REG_FACTOR);
        adc_current -= m_channelFlags->MIN_CC;
        return adc_current;
    }

    void portSelect::setVoltage(float value)
    {
        if (!isChannelOn)
            return;

        MP.selectChannel(channel_id);
        // uint16_t dacValue = (uint16_t)(value * 4095 / 30);
        if (value != Dac_voltage)
        {
            PRINT("cv ");
            Serial.print(value, 6);
            PRINT(" old ");
            Serial.println(Dac_V.getVoltage(), 6);
            Dac_V.setVoltage(value);
            Dac_voltage = value;
        }
    }

    void portSelect::setCurrent(float value)
    {
        if (!isChannelOn)
            return;

        MP.selectChannel(channel_id);
        // uint16_t dacValue = (uint16_t)(value * 4095 / 30);
        if (value != Dac_current)
        {
            PRINT("cc ");
            PRINTLN(value);
            Dac_I.setVoltage(value);
            Dac_current = value;
        }
    }

    portSelect channal1(0x0);
    portSelect channal2(0x1);
    portSelect channal3(0x2);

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
                m_chArray[i]->setChannelOn(MainInterface::m_chArray[i]->isPower());
                m_chArray[i]->setVoltage(MainInterface::m_chArray[i]->m_memoryFlags.DEFINED_CV);
                m_chArray[i]->setCurrent(MainInterface::m_chArray[i]->m_memoryFlags.DEFINED_CC);

                float vol = m_chArray[i]->readOutVoltage();
                float cur = m_chArray[i]->readOutCurrent();

                float icur = m_chArray[i]->ReadInCurrent();

                if (isFree)
                {
                    MainInterface::m_chArray[i]->outputValues.setVoltage(vol);
                    MainInterface::m_chArray[i]->outputValues.setCurrent(cur);

                    MainInterface::m_chArray[i]->inputValues.setVoltage(220);
                    MainInterface::m_chArray[i]->inputValues.setCurrent(icur);
                }
            }
        }
    }
}
//  -- END OF FILE --
