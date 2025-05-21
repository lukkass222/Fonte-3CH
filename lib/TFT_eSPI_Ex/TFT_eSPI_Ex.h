
#pragma once

#include <TFT_eSPI.h> // Biblioteca do display TFT
#include <canvas/rect.h>

class TFT_eSPI_Ex : public TFT_eSPI
{
public:
    void drawFastVLine(int32_t x, int32_t y, int32_t h, uint32_t color)
    {
        TFT_eSPI::drawFastVLine(x, y, h, color);
    }
    void drawFastVLine(const NanoRect &rect, uint32_t color)
    {
        TFT_eSPI::drawFastVLine(rect.p1.x, rect.p1.y, rect.height(), color);
    }

    void fillRect(int32_t x, int32_t y, int32_t w, int32_t h, uint32_t color)
    {
        TFT_eSPI::fillRect(x, y, w, h, color);
    }
    void fillRect(const NanoRect &rec, uint32_t color)
    {
        TFT_eSPI::fillRect(rec.p1.x, rec.p1.y, rec.width(), rec.height(), color);
    }

    void drawRect(const NanoRect &rect, uint32_t color)
    {
        TFT_eSPI::drawRect(rect.p1.x, rect.p1.y, rect.width(), rect.height(), color);
    }
    void drawRect(int32_t x, int32_t y, int32_t w, int32_t h, uint32_t color)
    {
        TFT_eSPI::drawRect(x, y, w, h, color);
    }
    void drawRect(const NanoRect &rect, const uint8_t borda, const uint32_t &color)
    {
        const uint_fast16_t x = rect.p1.x;
        const uint_fast16_t y = rect.p1.y;
        const uint_fast16_t w = rect.width();
        const uint_fast16_t h = rect.height();

        for (uint_fast8_t i = 0; i < borda; i++)
        {
            //  TFT_eSPI::drawRect(x + i, y + i, w - i, h - i, TFT_WHITE);
            TFT_eSPI::drawFastHLine(x, y + i, w, color);
            TFT_eSPI::drawFastHLine(x, y + (h - 1) - i, w, color);
            // Avoid drawing corner pixels twice
            TFT_eSPI::drawFastVLine(x + i, y + 1, h - 2, color);
            TFT_eSPI::drawFastVLine(x + (w - 1) - i, y + 1, h - 2, color);
        }
    }

    /***************************************************************************************
    ** Function name:           getTextColor
    ** Description:             get the font foreground colour
    ***************************************************************************************/
    uint32_t getTextColor()
    {
        return textcolor;
    }

    /***************************************************************************************
    ** Function name:           getTextBgColor
    ** Description:             get the font background colour
    ***************************************************************************************/
    uint32_t getTextBgColor()
    {
        return textbgcolor;
    }

    /***************************************************************************************
    ** Function name:           invertColors
    ** Description:             Changes foreground and background colors
    ***************************************************************************************/
    void invertColors()
    {
        uint32_t cor = textcolor;

        textcolor = textbgcolor;
        textbgcolor = cor;
    }

#ifdef LOAD_GFXFF
    bool isFreeFont()
    {
        return gfxFont != NULL;
    }
#endif
};
