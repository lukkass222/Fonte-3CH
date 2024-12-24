/*
    MIT License

    Copyright (c) 2017-2020, Alexey Dynda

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
 * @file canvas/canvas_types.h Basic structures of canvas gfx library
 */

#pragma once

#include "canvas/UserSettings.h"

#if defined(ARDUINO)
#include <Arduino.h>
#elif defined(__AVR__)
#include <avr/pgmspace.h>
#else
#endif

/** Macro to generate 8-bit color */
#define RGB_COLOR8(r, g, b) ((r & 0xE0) | ((g >> 3) & 0x1C) | (b >> 6))

/** Macro to generate 4-bit monochrome color from gray component */
#define GRAY_COLOR4(gray) (((gray >> 4) & 0x0F) | (gray & 0xF0))

/** Macro to generate 4-bit monochrome color from RGB */
#define RGB_COLOR4(r, g, b) ((r >> 2) + (g >> 1) + (b >> 2))

/** Macro to convert 8-bit RGB to 4-bit monochrome format */
#define RGB8_TO_GRAY4(rgb) ((rgb >> 6) + ((rgb >> 2) & 0x07) + (rgb & 0x03))

/** Macro to generate 16-bit RGB color */
#define RGB_COLOR16(r, g, b) (((r << 8) & 0xF800) | ((g << 3) & 0x07E0) | (b >> 3))

/** Macro to convert 3-3-2 color to 5-6-5 color */
#define RGB8_TO_RGB16(c)                                                                                               \
    ((((uint16_t)c & 0b11100000) << 8) | (((uint16_t)c & 0b00011100) << 6) | (((uint16_t)c & 0b00000011) << 3))

/** Macro to convert 5-6-5 color to 3-3-2 color */
#define RGB16_TO_RGB8(c)                                                                                               \
    (((uint16_t)(c >> 8) & 0b11100000) | ((uint16_t)(c >> 6) & 0b00011100) | ((uint16_t)(c >> 3) & 0b00000011))

#if defined(__AVR_ATtiny25__) || defined(__AVR_ATtiny45__) || defined(__AVR_ATtiny85__) ||                             \
    defined(__AVR_ATtiny24__) || defined(__AVR_ATtiny44__) || defined(__AVR_ATtiny84__)
/** internal int type, used by the library. Important for uC with low SRAM */
typedef int8_t lcdint_t;
/** internal int type, used by the library. Important for uC with low SRAM */
typedef uint8_t lcduint_t;
#else
/** internal int type, used by the library. Important for uC with low SRAM */
typedef int lcdint_t;
/** internal int type, used by the library. Important for uC with low SRAM */
typedef unsigned int lcduint_t;
#endif



/**
 * Describes menu object
 */
typedef struct
{
    /// list of menu items of the menu
    const char **items;
    /// count of menu items in the menu
    uint8_t count;
    /// currently selected item. Internally updated.
    uint8_t selection;
    /// selected item, when last redraw operation was performed. Internally updated.
    uint8_t oldSelection;
    /// position of menu scrolling. Internally updated
    uint8_t scrollPosition;
    /// top offset
    lcdint_t top;
    /// left offset
    lcdint_t left;
    /// width of menu
    lcduint_t width;
    /// height of menu
    lcduint_t height;
} SAppMenu;
