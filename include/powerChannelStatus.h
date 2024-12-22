#include <interfaceFlags.h>
#include <globalFlags.h>

#pragma once
/**
 * salva e carrega a memoria do tipo memoryFlags
 */
namespace PowerChannelStatus
{

    bool loop()
    {
        return 1;
    }

    CallbackFunc start(const bool status)
    {
        PRINT("power channel\t");
        PRINT(status ? "ON\n" : "OFF\n");
        button_CH.setTitle(channel_On_Off_Titles[status]);
        button_CH.show(display);

        return PowerChannelStatus::loop;
    }
}