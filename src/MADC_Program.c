#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "MRCC_Interface.h"
#include "MADC_Interface.h"
#include "MADC_Private.h"

// Global variables to store ADC configuration
static ADC_Resolution_t Global_Resolution;
static ADC_Align_t Global_Align;

// Function to initialize ADC with specified resolution and alignment
void MADC_voidInit(ADC_Resolution_t copy_Resolution, ADC_Align_t copy_Align)
{
    /* Enable ADC1 clock */
    MRCC_voidEnablePeripheralClock(APB2_BUS, APB2_ADC1);
    
    /* Set ADC resolution */
    Global_Resolution = copy_Resolution;
    switch(copy_Resolution)
    {
        case ADC_RESOLUTION_12BIT:
            CLR_BIT(ADC1->CR1, ADC_RES_BIT24);
            CLR_BIT(ADC1->CR1, ADC_RES_BIT25);
            break;
        case ADC_RESOLUTION_10BIT:
            SET_BIT(ADC1->CR1, ADC_RES_BIT24);
            CLR_BIT(ADC1->CR1, ADC_RES_BIT25);
            break;
        case ADC_RESOLUTION_8BIT:
            CLR_BIT(ADC1->CR1, ADC_RES_BIT24);
            SET_BIT(ADC1->CR1, ADC_RES_BIT25);
            break;
        case ADC_RESOLUTION_6BIT:
            SET_BIT(ADC1->CR1, ADC_RES_BIT24);
            SET_BIT(ADC1->CR1, ADC_RES_BIT25);
            break;
    }
    
    /* Set data aligend (left or right) */
    Global_Align = copy_Align;
    if(copy_Align == ADC_ALIGN_LEFT)
    {
        SET_BIT(ADC1->CR2, 11);
    }
    else
    {
        CLR_BIT(ADC1->CR2, 11);
    }
    
    /* Power up ADC */
    SET_BIT(ADC1->CR2, ADC_ADON);
    
    /* Set longer sample time for better accuracy (480 cycles for channel 0) */
    ADC1->SMPR2 = (ADC_SAMPLE_CYCLES_480 << (3 * 0)); // For channel 0
    
    /* Wait for ADC to stabilize */
    for(volatile u32 i = 0; i < 10000; i++);
}

// Function to read ADC channel value
u16 MADC_u16ReadChannel(ADC_Channel_t copy_Channel)
{
    u16 Local_u16Result = 0;
    
    /* Set channel in SQR3 register */
    ADC1->SQR3 = copy_Channel & 0x1F;
    
    /* Start ADC conversion */
    SET_BIT(ADC1->CR2, ADC_SWSTART);
    
    /* Wait for conversion to complete */
    while(!GET_BIT(ADC1->SR, ADC_EOC));
    
    /* Read conversion result */
    Local_u16Result = ADC1->DR;
    
    /* Adjust result based on alignment setting */
    if(Global_Align == ADC_ALIGN_LEFT)
    {
        switch(Global_Resolution)
        {
            case ADC_RESOLUTION_12BIT:
                Local_u16Result >>= 4;
                break;
            case ADC_RESOLUTION_10BIT:
                Local_u16Result >>= 6;
                break;
            case ADC_RESOLUTION_8BIT:
                Local_u16Result >>= 8;
                break;
            case ADC_RESOLUTION_6BIT:
                Local_u16Result >>= 10;
                break;
        }
    }
    
    return Local_u16Result;
}

// Function to start ADC conversion without waiting
void MADC_voidStartConversion(ADC_Channel_t copy_Channel)
{
    /* Set channel in SQR3 register */
    ADC1->SQR3 = copy_Channel & 0x1F;
    
    /* Start ADC conversion */
    SET_BIT(ADC1->CR2, ADC_SWSTART);
}

// Function to get ADC conversion result
u16 MADC_u16GetResult(void)
{
    u16 Local_u16Result = ADC1->DR;
    
    /* Adjust result based on alignment setting */
    if(Global_Align == ADC_ALIGN_LEFT)
    {
        switch(Global_Resolution)
        {
            case ADC_RESOLUTION_12BIT:
                Local_u16Result >>= 4;
                break;
            case ADC_RESOLUTION_10BIT:
                Local_u16Result >>= 6;
                break;
            case ADC_RESOLUTION_8BIT:
                Local_u16Result >>= 8;
                break;
            case ADC_RESOLUTION_6BIT:
                Local_u16Result >>= 10;
                break;
        }
    }
    
    return Local_u16Result;
}

// Function to check ADC conversion status
u8 MADC_u8GetConversionStatus(void)
{
    return GET_BIT(ADC1->SR, ADC_EOC);
}
