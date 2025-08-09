#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "MADC_Interface.h"
#include "LM35_interface.h"
#include "LM35_private.h"

// Function to get raw ADC value for debugging
u16 LM35_u16GetRawADCValue(LM35_Config *lm35)
{
    if(lm35 == NULL)
    {
        return 0;
    }
    
    return MADC_u16ReadChannel(lm35->Copy_u8LM35Channel);
}

// Function to read temperature from LM35 sensor
u8 LM35_u8GetTemp(LM35_Config *lm35, u16 *Copy_u16TempValue)
{
    u8 Local_u8ErrorState = 0;
    u16 Local_u16ADCResult = 0;
    u32 Local_u32AnalogSignal = 0;
    u32 Local_u32ADCRefrence = 0;

    // Check for null pointers
    if((lm35 == NULL) || (Copy_u16TempValue == NULL))
    {
        Local_u8ErrorState = 1;
        return Local_u8ErrorState;
    }

    // Read ADC value
    Local_u16ADCResult = MADC_u16ReadChannel(lm35->Copy_u8LM35Channel);
    
    // Check if sensor is disconnected (very low ADC value)
    if(Local_u16ADCResult < 5) // Less than 5 means sensor is disconnected
    {
        *Copy_u16TempValue = 0; // Zero temperature
        return 0; // Success but sensor disconnected
    }

    // Calculate reference voltage in millivolts
    Local_u32ADCRefrence = lm35->Copy_u8ADCVoltageRefrence * 1000; // Convert to millivolts

    // Calculate voltage from ADC
    if(lm35->Copy_u8ADCRes == ADC_RES_10_BIT)
    {
        // ADC 10-bit: 0-1023
        Local_u32AnalogSignal = ((u32)Local_u16ADCResult * Local_u32ADCRefrence) / 1024UL;
    }
    else if(lm35->Copy_u8ADCRes == ADC_RES_8_BIT)
    {
        // ADC 8-bit: 0-255
        Local_u32AnalogSignal = ((u32)Local_u16ADCResult * Local_u32ADCRefrence) / 256UL;
    }
    else
    {
        Local_u8ErrorState = 1;
        return Local_u8ErrorState;
    }

    // Convert voltage to temperature
    // LM35 provides 10mV per degree Celsius
    // Temperature = Voltage in millivolts / 10
    u32 tempCelsius = Local_u32AnalogSignal / 10;
    
    // Convert to 0.1 degree precision (multiply by 10)
    *Copy_u16TempValue = tempCelsius * 10;
    
    return Local_u8ErrorState;
}

// Function to calibrate the sensor
u8 LM35_u8Calibrate(LM35_Config *lm35, u16 knownTemp, u16 *offset)
{
    u8 Local_u8ErrorState = 0;
    u16 Local_u16MeasuredTemp = 0;
    
    // Read current temperature
    if(LM35_u8GetTemp(lm35, &Local_u16MeasuredTemp) == 0)
    {
        // Calculate difference between known and measured temperature
        *offset = (knownTemp * 10) - Local_u16MeasuredTemp;
        Local_u8ErrorState = 0;
    }
    else
    {
        Local_u8ErrorState = 1;
    }
    
    return Local_u8ErrorState;
}

// Function to read temperature with high accuracy (average of multiple readings)
u8 LM35_u8GetTempAccurate(LM35_Config *lm35, u16 *Copy_u16TempValue)
{
    u8 Local_u8ErrorState = 0;
    u32 Local_u32Sum = 0;
    u8 Local_u8ValidReadings = 0;
    u16 Local_u16TempValue = 0;
    u8 Local_u8DisconnectedCount = 0;
    
    // Take 3 readings and average them for accuracy
    for(u8 i = 0; i < 3; i++)
    {
        if(LM35_u8GetTemp(lm35, &Local_u16TempValue) == 0)
        {
            if(Local_u16TempValue == 0) // Sensor disconnected
            {
                Local_u8DisconnectedCount++;
            }
            else
            {
                Local_u32Sum += Local_u16TempValue;
                Local_u8ValidReadings++;
            }
        }
        // Small delay between readings
        for(volatile u16 j = 0; j < 500; j++);
    }
    
    // If most readings indicate sensor is disconnected
    if(Local_u8DisconnectedCount >= 2)
    {
        *Copy_u16TempValue = 0; // Zero temperature
        return 0; // Success but sensor disconnected
    }
    
    if(Local_u8ValidReadings > 0)
    {
        *Copy_u16TempValue = Local_u32Sum / Local_u8ValidReadings;
        Local_u8ErrorState = 0;
    }
    else
    {
        Local_u8ErrorState = 1;
    }
    
    return Local_u8ErrorState;
}

// Function to read temperature with calibration offset
u8 LM35_u8GetTempCalibrated(LM35_Config *lm35, u16 *Copy_u16TempValue, u16 offset)
{
    u8 Local_u8ErrorState = 0;
    u16 Local_u16TempValue = 0;
    
    // Read basic temperature
    if(LM35_u8GetTemp(lm35, &Local_u16TempValue) == 0)
    {
        // Apply calibration offset
        *Copy_u16TempValue = Local_u16TempValue + offset;
        Local_u8ErrorState = 0;
    }
    else
    {
        Local_u8ErrorState = 1;
    }
    
    return Local_u8ErrorState;
}

// Function to get analog signal value
u8 LM35_u8GetAnalogSignal(LM35_Config *lm35, u16 *Local_u16AnalogSignal)
{
    u8 Local_u8ErrorState = 0;
    u16 Local_u16ADCResult = 0;
    u32 Local_u32ADCRefrence = 0;

    // Check for null pointers
    if((lm35 == NULL) || (Local_u16AnalogSignal == NULL))
    {
        Local_u8ErrorState = 1;
        return Local_u8ErrorState;
    }

    // Calculate reference voltage
    Local_u32ADCRefrence = lm35->Copy_u8ADCVoltageRefrence * 1000;
    Local_u16ADCResult = MADC_u16ReadChannel(lm35->Copy_u8LM35Channel);

    // Calculate analog signal based on ADC resolution
    if(lm35->Copy_u8ADCRes == ADC_RES_10_BIT)
    {
        *Local_u16AnalogSignal = (u16)(((u32)Local_u16ADCResult * Local_u32ADCRefrence) / 1024UL);
    }
    else if(lm35->Copy_u8ADCRes == ADC_RES_8_BIT)
    {
        *Local_u16AnalogSignal = (u16)(((u32)Local_u16ADCResult * Local_u32ADCRefrence) / 256UL);
    }
    else
    {
        Local_u8ErrorState = 1;
        return Local_u8ErrorState;
    }

    return Local_u8ErrorState;
}
