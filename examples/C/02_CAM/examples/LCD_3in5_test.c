/*****************************************************************************
* | File      	:   LCD_3in5_test.c
* | Author      :   Waveshare team
* | Function    :   3inch5 LCD test demo
* | Info        :
*----------------
* |	This version:   V1.0
* | Date        :   2025-03-13
* | Info        :
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to  whom the Software is
# furished to do so, subject to the following conditions:
#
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
#include "LCD_Test.h"
#include "LCD_3in5.h"
#include "DEV_Config.h"
#include "cam.h"
#include "psram_tool.h"
#include "rp_pico_alloc.h"
#include "pico/multicore.h"

int LCD_3in5_test(void)
{
    if(DEV_Module_Init()!=0){
        return -1;
    }

    /* LCD Init */
    printf("3.5inch LCD demo...\r\n");
    LCD_3IN5_Init(VERTICAL);
    LCD_3IN5_Clear(WHITE);
    DEV_SET_PWM(100);

    init_cam();          // initialize camera
    config_cam_buffer(); // config buffer
    start_cam();         // start streaming

    /* Create a new image cache named IMAGE_RGB and fill it with white */
    Paint_NewImage((UBYTE *)cam_ptr,LCD_3IN5.WIDTH,LCD_3IN5.HEIGHT, 0, WHITE);
    Paint_SetScale(65);
    Paint_Clear(WHITE);
    sleep_ms(10);

    while(1)
    {
        if (buffer_ready)
        {
            Paint_DrawImage((UBYTE *)cam_ptr, 0, 0, LCD_3IN5.WIDTH, LCD_3IN5.HEIGHT);

            LCD_3IN5_Display((UBYTE *)cam_ptr);

            buffer_ready = false;  // Reset the flag
        }
    }
}
