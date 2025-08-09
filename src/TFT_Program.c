
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include <string.h>

#include "MGPIO_Interface.h"
#include "MSTK_Interface.h"
#include "MSPI_Interface.h"

#include"imag_sr.h"
#include "TFT_Interface.h"
#include "TFT_Config.h"

void HTFT_voidInit()
{
	MGPIO_voidSetMode(TFT_PORT,RST_PIN,OUTPUT);
	MGPIO_voidSetOutputConfig(TFT_PORT,RST_PIN,Push_Pull,Low_Speed);
	MGPIO_voidSetMode(TFT_PORT,CONTROL_PIN,OUTPUT);
	MGPIO_voidSetOutputConfig(TFT_PORT,CONTROL_PIN,Push_Pull,Low_Speed);

	//Reset Sequence
	MGPIO_voidSetPinValue(TFT_PORT,RST_PIN,HIGH);
	MSTK_voidDelayus(100);
	MGPIO_voidSetPinValue(TFT_PORT,RST_PIN,LOW);
	MSTK_voidDelayus(1);
	MGPIO_voidSetPinValue(TFT_PORT,RST_PIN,HIGH);
	MSTK_voidDelayus(100);
	MGPIO_voidSetPinValue(TFT_PORT,RST_PIN,LOW);
	MSTK_voidDelayus(100);
	MGPIO_voidSetPinValue(TFT_PORT,RST_PIN,HIGH);
	MSTK_voidDelayms(120);

	//Sleep Out
	HTFT_voidWriteCMD(SLEEP_OUT);
	MSTK_voidDelayms(10);

	//Select color mode
	HTFT_voidWriteCMD(COLOR_MODE);
	HTFT_voidWriteData(RGB565);

	//Diplay on
	HTFT_voidWriteCMD(DISPLAY_ON);
}
void HTFT_voidWriteData(u8 Copy_u8Data)
{
	MGPIO_voidSetPinValue(TFT_PORT,CONTROL_PIN,HIGH);
	(void)MSPI_u16Tranceive(Copy_u8Data);
}
void HTFT_voidWriteCMD(u8 Copy_u8CMD)
{
	MGPIO_voidSetPinValue(TFT_PORT,CONTROL_PIN,LOW);
	(void)MSPI_u16Tranceive(Copy_u8CMD);
}
void HTFT_voidDisplay(const u16*Copy_pu16PTR)
{
	u16 Local_u16Iterator;
	u8 Local_u8HighPart,Local_u8LowPart;

	//Set x
	HTFT_voidWriteCMD(X_Direction);
	HTFT_voidWriteData(START_X_B0);
	HTFT_voidWriteData(START_X_B1);
	HTFT_voidWriteData(END_X_B0);
	HTFT_voidWriteData(END_X_B1);

	//set y
	HTFT_voidWriteCMD(Y_Direction);
	HTFT_voidWriteData(START_Y_B0);
	HTFT_voidWriteData(START_Y_B1);
	HTFT_voidWriteData(END_Y_B0);
	HTFT_voidWriteData(END_Y_B1);

	//Write on screen
	HTFT_voidWriteCMD(SCREEN_WRITE);
	for(Local_u16Iterator=0;Local_u16Iterator<IMAGE_SIZE;Local_u16Iterator++)
	{
		Local_u8LowPart=(u8)Copy_pu16PTR[Local_u16Iterator];
		Local_u8HighPart=(u8)(Copy_pu16PTR[Local_u16Iterator]>>8);
		HTFT_voidWriteData(Local_u8HighPart);
		HTFT_voidWriteData(Local_u8LowPart);
	}
}


// set draw pixcelis on screen
static void HTFT_voidSetWindow(u16 x0, u16 y0, u16 x1, u16 y1) {
    HTFT_voidWriteCMD(X_Direction);
    HTFT_voidWriteData(x0 >> 8); HTFT_voidWriteData(x0 & 0xFF);
    HTFT_voidWriteData(x1 >> 8); HTFT_voidWriteData(x1 & 0xFF);

    HTFT_voidWriteCMD(Y_Direction);
    HTFT_voidWriteData(y0 >> 8); HTFT_voidWriteData(y0 & 0xFF);
    HTFT_voidWriteData(y1 >> 8); HTFT_voidWriteData(y1 & 0xFF);

    HTFT_voidWriteCMD(SCREEN_WRITE);
}

// draw character on screen (position,character,color,background)
void HTFT_voidDrawChar(u16 x, u16 y, char c, u16 color, u16 bgColor) {
    u8 charIndex = 0;

    //  arrange of character
    if(c >= '0' && c <= '9') charIndex = c - '0' + 1;
    else if(c >= 'A' && c <= 'Z') charIndex = c - 'A' + 11;
    else if(c >= 'a' && c <= 'z') charIndex = c - 'a' + 11;
    else {
        switch(c) {
            case ' ': charIndex = 0; break;
            case '-': charIndex = 38; break;
            case ':': charIndex = 39; break;
            case '.': charIndex = 40; break;
            default: charIndex = 0;
        }
    }

    for(u8 row = 0; row < 8; row++) {
        u8 line = font_8x8[charIndex][row];
        for(u8 col = 0; col < 8; col++) {
            u16 pixelX = x + col;
            u16 pixelY = y + row;

            HTFT_voidSetWindow(pixelX, pixelY, pixelX, pixelY);

            if(line & (1 << col)) {
                HTFT_voidWriteData(color >> 8);
                HTFT_voidWriteData(color & 0xFF);
            } else {
                HTFT_voidWriteData(bgColor >> 8);
                HTFT_voidWriteData(bgColor & 0xFF);
            }
        }
    }
}

void HTFT_voidDisplayString(u16 x, u16 y, const u8* str, u16 color) {
    u16 currentX = x;
    u16 bgColor = 0x0000;

    while(*str) {
        HTFT_voidDrawChar(currentX, y, *str++, color, bgColor);
        currentX += 8;
    }
}
// numbers convert to string
void intToString(u32 num, u8* str) {
    u32 i = 0;
    u32 j = 0;
    u8 temp[10];

    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }

    while (num > 0) {
        temp[i++] = (num % 10) + '0';
        num /= 10;
    }

    for (j = 0; j < i; j++) {
        str[j] = temp[i - j - 1];
    }
    str[i] = '\0';
}

void int16ToString(s16 num, u8* str) {
    u32 i = 0;
    u32 j = 0;
    u8 temp[10];
    u8 isNegative = 0;

    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }

    if (num < 0) {
        isNegative = 1;
        num = -num;
    }

    while (num > 0) {
        temp[i++] = (num % 10) + '0';
        num /= 10;
    }

    if (isNegative) {
        str[0] = '-';
        for (j = 0; j < i; j++) {
            str[j + 1] = temp[i - j - 1];
        }
        str[i + 1] = '\0';
    } else {
        for (j = 0; j < i; j++) {
            str[j] = temp[i - j - 1];
        }
        str[i] = '\0';
    }
}

void floatToString(u16 num, u8* str) {
    u32 i = 0;
    u32 j = 0;
    u8 temp[10];
    u16 wholePart = num / 10;
    u16 decimalPart = num % 10;

    if (wholePart == 0) {
        str[0] = '0';
        str[1] = '.';
        str[2] = decimalPart + '0';
        str[3] = '\0';
        return;
    }

    while (wholePart > 0) {
        temp[i++] = (wholePart % 10) + '0';
        wholePart /= 10;
    }

    for (j = 0; j < i; j++) {
        str[j] = temp[i - j - 1];
    }
    
    str[i] = '.';
    str[i + 1] = decimalPart + '0';
    str[i + 2] = '\0';
}

void HTFT_voidClearArea(u16 x, u16 y, u16 width, u16 height, u16 color) {
    u16 i, j;
    
    for(j = 0; j < height; j++) {
        for(i = 0; i < width; i++) {
            HTFT_voidSetWindow(x + i, y + j, x + i, y + j);
            HTFT_voidWriteData(color >> 8);
            HTFT_voidWriteData(color & 0xFF);
        }
    }
}

void HTFT_voidClearScreen(u16 color) {
    u16 x, y;
    
    for(y = 0; y < 160; y++) {
        for(x = 0; x < 128; x++) {
            HTFT_voidSetWindow(x, y, x, y);
            HTFT_voidWriteData(color >> 8);
            HTFT_voidWriteData(color & 0xFF);
        }
    }
}
