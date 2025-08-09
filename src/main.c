#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include <string.h>

#include "MRCC_Interface.h"
#include "MGPIO_Interface.h"
#include "MGPIO_Private.h"
#include "MSTK_Interface.h"
#include "MSPI_Interface.h"
#include "TFT_Interface.h"
#include  "imag.h"
#include "MADC_Interface.h"
#include "LM35_interface.h"
#include "MUART_Interface.h"

int main() {
    // System Init
    MRCC_voidInit();

    MRCC_voidEnablePeripheralClock(AHB1_BUS, AHB1_GPIOA);
    MRCC_voidEnablePeripheralClock(AHB1_BUS, AHB1_GPIOC);
    MRCC_voidEnablePeripheralClock(APB2_BUS, APB2_SPI1);
    MRCC_voidEnablePeripheralClock(APB2_BUS, APB2_ADC1);
    MRCC_voidEnablePeripheralClock(APB2_BUS, APB2_USART1);

    MSTK_voidInit();

    // GPIO Config
    MGPIO_voidSetMode(PORTA, PIN3, Analog);  // ADC pin

    // SPI
    MGPIO_voidSetMode(PORTA, PIN4, Alternative_Func);
    MGPIO_voidSetAlternativeConfig(PORTA, PIN4, AF5);  //MOSI
    MGPIO_voidSetMode(PORTA, PIN5, Alternative_Func);
    MGPIO_voidSetAlternativeConfig(PORTA, PIN5, AF5);   //MISO
    MGPIO_voidSetMode(PORTA, PIN6, Alternative_Func);
    MGPIO_voidSetAlternativeConfig(PORTA, PIN6, AF5);  //TX
    MGPIO_voidSetMode(PORTA, PIN7, Alternative_Func);
    MGPIO_voidSetAlternativeConfig(PORTA, PIN7, AF5);   //RX

    // UART
    MGPIO_voidSetMode(PORTA, PIN9, Alternative_Func);
    MGPIO_voidSetAlternativeConfig(PORTA, PIN9, AF7);  //TX
    MGPIO_voidSetMode(PORTA, PIN10, Alternative_Func);
    MGPIO_voidSetAlternativeConfig(PORTA, PIN10, AF7);   //RX

    // Buttons
    MGPIO_voidSetMode(PORTC, PIN13, INPUT);
    MGPIO_voidSetInputConfig(PORTC, PIN13, PULLUP);  // Reset
    MGPIO_voidSetMode(PORTC, PIN14, INPUT);
    MGPIO_voidSetInputConfig(PORTC, PIN14, PULLUP);  // Send

    // Init peripherals
    MSPI_voidMasterInit();
    MADC_voidInit(ADC_RESOLUTION_10BIT, ADC_ALIGN_RIGHT);
    MUART_voidInit();
    HTFT_voidInit();

    HTFT_voidDisplay(arr1);    //display image
    MSTK_voidDelayms(10000);
    HTFT_voidClearScreen(0x0000);

    // Static UI
    HTFT_voidDisplayString(10, 10, (const u8*)"LM35 Temperature", 0x07E0);
    HTFT_voidDisplayString(10, 25, (const u8*)"Sensor Project", 0x07E0);
    HTFT_voidDisplayString(10, 50, (const u8*)"Temperature:", 0xFFFF);
    HTFT_voidDisplayString(10, 70, (const u8*)"Celsius", 0xF81F);
    HTFT_voidDisplayString(10, 90, (const u8*)"Status:", 0xFFFF);
    HTFT_voidDisplayString(10, 110, (const u8*)"Time:", 0x001F);
    HTFT_voidDisplayString(70, 110, (const u8*)"sec", 0x001F);
    HTFT_voidDisplayString(10, 130, (const u8*)"Condition:", 0xFFFF);
    HTFT_voidDisplayString(10, 150, (const u8*)"ADC Value:", 0xFFFF);

    LM35_Config lm35Config = {
        .Copy_u8LM35Channel = ADC_CHANNEL3,
        .Copy_u8ADCVoltageRefrence = 3,
        .Copy_u8ADCRes = ADC_RES_10_BIT
    };

    u16 tempValue;
    u8 tempStr[10];
    u32 timeCounter = 0;
    u16 adcValue;
    u8 adcStr[10];
    u8 timeStr[10];

    while(1) {
        // Check Reset Button
        if (MGPIO_u8GetPinValue(PORTC, PIN13) == LOW) {
            timeCounter = 0;
            HTFT_voidClearScreen(0x0000);
            HTFT_voidDisplayString(10, 10, (const u8*)"Reset Mode", 0xF800);
            MSTK_voidDelayms(1000);
            HTFT_voidClearScreen(0x0000);
        }

        // Check Send Button
        if (MGPIO_u8GetPinValue(PORTC, PIN14) == LOW)
      {
            MUART_voidSendString((u8*)"Temp: ");
            MUART_voidSendString((u8*)tempStr);
            MUART_voidSendString((u8*)"\r\n");
            HTFT_voidDisplayString(10, 200, (const u8*)"Sending...", 0x07E0);
            MSTK_voidDelayms(500);
            HTFT_voidClearArea(10, 200, 100, 8, 0x0000);
        }

        adcValue = LM35_u16GetRawADCValue(&lm35Config);
        intToString(adcValue, adcStr);
        HTFT_voidClearArea(100, 150, 48, 8, 0x0000);
        HTFT_voidDisplayString(100, 150, adcStr, 0xFFE0);

        if (LM35_u8GetTempAccurate(&lm35Config, &tempValue) == 0) {
            if (tempValue == 0) {
                HTFT_voidClearArea(100, 50, 96, 8, 0x0000);
                HTFT_voidDisplayString(100, 50, (const u8*)"DISCONNECTED", 0xF800);
                HTFT_voidClearArea(60, 90, 48, 8, 0x0000);
                HTFT_voidDisplayString(60, 90, (const u8*)"ERROR", 0xF800);
                HTFT_voidClearArea(100, 130, 96, 8, 0x0000);
                HTFT_voidDisplayString(100, 130, (const u8*)"No Sensor", 0xF800);
            } else {
                floatToString(tempValue, tempStr);
                HTFT_voidClearArea(100, 50, 48, 8, 0x0000);
                HTFT_voidDisplayString(100, 50, tempStr, 0xFFE0);
                HTFT_voidClearArea(60, 90, 48, 8, 0x0000);
                HTFT_voidDisplayString(60, 90, (const u8*)"OK", 0x07E0);
                HTFT_voidClearArea(100, 130, 96, 8, 0x0000);
                if (tempValue < 100) {
                    HTFT_voidDisplayString(100, 130, (const u8*)"Low Temp", 0x07E0);
                } else if (tempValue > 300) {
                    HTFT_voidDisplayString(100, 130, (const u8*)"High Temp", 0xF800);
                } else {
                    HTFT_voidDisplayString(100, 130, (const u8*)"Normal", 0xFFE0);
                }
            }
        }

        intToString(timeCounter, timeStr);
        HTFT_voidClearArea(60, 110, 32, 8, 0x0000);
        HTFT_voidDisplayString(60, 110, timeStr, 0x001F);

        timeCounter++;
        MSTK_voidDelayms(1000);
    }
}
