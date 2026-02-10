/*****************************************************************************
* | File      	:   LCD_2in.h
* | Author      :   Waveshare team
* | Function    :   Hardware underlying interface
* | Info        :
*                Used to shield the underlying layers of each master 
*                and enhance portability
*----------------
* |	This version:   V1.0
* | Date        :   2025-03-13
* | Info        :   Basic version
*
******************************************************************************/
#ifndef __LCD_3IN5_H
#define __LCD_3IN5_H

#include "DEV_Config.h"
#include <stdint.h>

#include <stdlib.h>     //itoa()
#include <stdio.h>

#define LCD_3IN5_HEIGHT 480
#define LCD_3IN5_WIDTH 320

#define HORIZONTAL 0
#define VERTICAL   1

#define LCD_3IN5_SetBacklight(Value) ; 

typedef struct{
    UWORD WIDTH;
    UWORD HEIGHT;
    UBYTE SCAN_DIR;
}LCD_3IN5_ATTRIBUTES;
extern LCD_3IN5_ATTRIBUTES LCD_3IN5;

/********************************************************************************
function:	
			Macro definition variable name
********************************************************************************/
void LCD_3IN5_Init(UBYTE Scan_dir);
void LCD_3IN5_Clear(UWORD Color);
void LCD_3IN5_Display(UBYTE *Image);
void LCD_3IN5_SetWindows(UWORD Xstart, UWORD Ystart, UWORD Xend, UWORD Yend);
void LCD_3IN5_DisplayWindows(UWORD Xstart, UWORD Ystart, UWORD Xend, UWORD Yend, UBYTE *Image);
void LCD_3IN5_DisplayPoint(UWORD X, UWORD Y, UWORD Color);
void Handler_3IN5_LCD(int signo);
#endif
