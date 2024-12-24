/*
    MIT License

    Copyright (c) 2020, Alexey Dynda

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
    SOFTWARE.
*/
/**
 * @file v2/gui/button.h Button object definition
 */

#ifndef _LCDGFX_BUTTON_H_
#define _LCDGFX_BUTTON_H_

//#include "nano_gfx_types.h"
#include "canvas/point.h"
#include "canvas/rect.h"

/**
 * @ingroup LCD_GENERIC_API
 * @{
 */
#ifndef TL_DATUM

#define TL_DATUM 0 // Top left (default)
#define TC_DATUM 1 // Top centre
#define TR_DATUM 2 // Top right
#define ML_DATUM 3 // Middle left
#define CL_DATUM 3 // Centre left, same as above
#define MC_DATUM 4 // Middle centre
#define CC_DATUM 4 // Centre centre, same as above
#define MR_DATUM 5 // Middle right
#define CR_DATUM 5 // Centre right, same as above
#define BL_DATUM 6 // Bottom left
#define BC_DATUM 7 // Bottom centre
#define BR_DATUM 8 // Bottom right

#endif

/**
 * Class implements button object for lcdgfx library
 */
class LcdGfxButton
{
public:
    /**
     * Creates button object with the provided text.
     *
     * @param text button text
     * @param rect screen area to use for button
     */
    LcdGfxButton(const char *text = nullptr, const NanoRect &rect = {});

    /**
     * Shows button on the display.
     *
     * @param d display object
     */
    template <typename D>
    void show(D &d)
    {
        uint32_t _oldColor = d.getTextColor();
        uint32_t _oldbgColor = d.getTextBgColor();
        d.setTextColor(m_textColor, m_backgroundColor);

        updateSize(d);
        // d.invertColors();
        // d.fillRect(m_rect);
        d.fillRect(m_rect, d.getTextBgColor());
        // d.invertColors();

        if (m_focus)
        {
            d.fillRect(m_rect, d.getTextColor());
            d.invertColors();
        }
        else
        {
            d.drawRect(m_rect.p1.x, m_rect.p1.y, m_rect.width(), m_rect.height(), d.getTextColor());
        }

        {
            int xpos, ypos;

#define CENTER m_rect.p1.x + (m_rect.width() - d.textWidth(m_text)) / 2
#define MIDDLE m_rect.p1.y + (m_rect.height() - d.fontHeight()) / 2
#define RIGHT m_rect.p1.x + (m_rect.width() - d.textWidth(m_text) - 2)
#define LEFT m_rect.p1.x + 2
#define TOP m_rect.p1.y + 2
#define BOTTOM m_rect.p1.y + (m_rect.height() - d.fontHeight() - 2)

            switch (m_textdatum)
            {
            case TL_DATUM:
                xpos = LEFT;
                ypos = TOP;
            case TC_DATUM:
                xpos = CENTER;
                ypos = TOP;
                break;
            case TR_DATUM:
                xpos = RIGHT;
                ypos = TOP;
                break;
            case ML_DATUM:
                xpos = LEFT;
                ypos = MIDDLE;
                break;
            case MR_DATUM:
                xpos = RIGHT;
                ypos = MIDDLE;
                break;
            case BL_DATUM:
                xpos = LEFT;
                ypos = BOTTOM;
                break;
            case BC_DATUM:
                xpos = CENTER;
                ypos = BOTTOM;
                break;
            case BR_DATUM:
                xpos = RIGHT;
                ypos = BOTTOM;
                break;
            case MC_DATUM:
            default:
                xpos = CENTER;
                ypos = MIDDLE;
                break;
            }

            d.drawString(m_text, xpos, ypos);
        }

        if (m_focus)
        {
            d.invertColors();
        }

        d.setTextColor(_oldColor, _oldbgColor);
    }

    /**
     * Sets or removes focus on button. After this method call show()
     * to update button state on the display.
     *
     * @param focus focus state for the button
     */
    void setFocus(bool focus);

    /**
     * returns true if button in focus
     */
    bool isActive();

    /**
     * Sets new area for the button. Use show() method to update button state on the display.
     *
     * @param rect new button area
     */
    void setRect(const NanoRect &rect);

    /**
     * Returns size of button in pixels
     */
    const NanoPoint getSize();

    /**
     * Recturns rectangle area of the button
     */
    const NanoRect &getRect() const
    {
        return m_rect;
    }

    void setTitle(const char *text);

    /// @brief alinha o texto na horizontal
    void setTextDatum(uint8_t Alin = MC_DATUM);

    void setColor(uint16_t text, uint16_t background);

    void setTextSize(uint8_t size);
    /**
     * Auto updates buttons size if it is not set
     */
    template <typename D>
    void updateSize(D &d)
    {
        d.setTextSize(m_textSize);

        if (!m_rect.p2.x)
        {
            const lcduint_t width = d.textWidth(m_text);
            m_rect.p2.x = m_rect.p1.x + width - 1 + 8;
        }

        if (!m_rect.p2.y)
        {
            const lcduint_t height = d.fontHeight();
            m_rect.p2.y = m_rect.p1.y + height - 1 + 8;
        }
    }

private:
    bool m_focus = false;
    const char *m_text;
    NanoRect m_rect;
    uint8_t m_textdatum;
    uint32_t m_textColor = 0xffff;
    uint32_t m_backgroundColor = 0x0000;
    uint8_t m_textSize = 1;
};

#endif