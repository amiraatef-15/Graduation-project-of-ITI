
#ifndef HTFT_INTERFACE_H
#define HTFT_INTERFACE_H
#include "STD_TYPES.h"

void HTFT_voidInit();
void HTFT_voidWriteData(u8 Copy_u8Data);
void HTFT_voidWriteCMD(u8 Copy_u8CMD);
void HTFT_voidDisplay(const u16*Copy_pu16PTR);


void HTFT_voidDisplayString(u16 x, u16 y, const u8* str, u16 color);
void HTFT_voidDrawChar(u16 x, u16 y, char c, u16 color, u16 bgColor);
void intToString(u32 num, u8* str);
void int16ToString(s16 num, u8* str);
void floatToString(u16 num, u8* str);
void HTFT_voidClearScreen(u16 color);
void HTFT_voidClearArea(u16 x, u16 y, u16 width, u16 height, u16 color);
#endif
