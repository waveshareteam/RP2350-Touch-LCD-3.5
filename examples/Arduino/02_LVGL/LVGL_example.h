/*****************************************************************************
* | File        :   LVGL_example.h
* | Author      :   Waveshare team
* | Function    :   1.69inch LCD LVGL test demo
* | Info        :
*----------------
* |	This version:   V1.0
* | Date        :   2025-04-22
* | Info        :   
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to  whom the Software is
# furished to do so, subject to the following conditions:

# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS OR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
******************************************************************************/
#ifndef _LVGL_EXAMPLE_H_
#define _LVGL_EXAMPLE_H_


#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/util/datetime.h"
#include "DEV_Config.h"
#include "LCD_3in5.h"
#include "FT6336U.h"
#include "QMI8658.h"
#include "PCF85063A.h"
#include <lvgl.h>

#define DISP_HOR_RES 320
#define DISP_VER_RES 480

#define INPUTDEV_TS  1

void LVGL_Init(void);
void Widgets_Init(void);

#endif
