#ifndef LM35_INTERFACE_H_
#define LM35_INTERFACE_H_

#include "STD_TYPES.h"

// ADC Resolution definitions
#define ADC_RES_10_BIT 0
#define ADC_RES_8_BIT  1

// LM35 Sensor Configuration Structure
typedef struct
{
    u8 Copy_u8LM35Channel;        // ADC channel number (e.g., ADC_CHANNEL3 for PA3)
    u8 Copy_u8ADCVoltageRefrence; // Reference voltage in volts (e.g., 3 for 3V)
    u8 Copy_u8ADCRes;             // ADC resolution (ADC_RES_10_BIT or ADC_RES_8_BIT)
} LM35_Config;

// Function prototypes for LM35 sensor operations

// Basic temperature reading function
u8 LM35_u8GetTemp(LM35_Config *lm35, u16 *Copy_u16TempValue);

// High accuracy temperature reading (averages multiple readings)
u8 LM35_u8GetTempAccurate(LM35_Config *lm35, u16 *Copy_u16TempValue);

// Sensor calibration function
u8 LM35_u8Calibrate(LM35_Config *lm35, u16 knownTemp, u16 *offset);

// Temperature reading with calibration offset
u8 LM35_u8GetTempCalibrated(LM35_Config *lm35, u16 *Copy_u16TempValue, u16 offset);

// Get analog signal value from sensor
u8 LM35_u8GetAnalogSignal(LM35_Config *lm35, u16 *Local_u16AnalogSignal);

// Debug function to get raw ADC value
u16 LM35_u16GetRawADCValue(LM35_Config *lm35);

#endif /* LM35_INTERFACE_H_ */