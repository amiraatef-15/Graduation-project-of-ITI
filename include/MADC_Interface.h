#ifndef MADC_INTERFACE_H_
#define MADC_INTERFACE_H_

#include "STD_TYPES.h"

// ADC Channel definitions
typedef enum{
	ADC_CHANNEL0,
	ADC_CHANNEL1,
	ADC_CHANNEL2,
	ADC_CHANNEL3,
	ADC_CHANNEL4,
	ADC_CHANNEL5,
	ADC_CHANNEL6,
	ADC_CHANNEL7,
	ADC_CHANNEL8,
	ADC_CHANNEL9,
	ADC_CHANNEL10,
	ADC_CHANNEL11,
	ADC_CHANNEL12,
	ADC_CHANNEL13,
	ADC_CHANNEL14,
	ADC_CHANNEL15
} ADC_Channel_t;

// ADC Resolution definitions
typedef enum{
	ADC_RESOLUTION_12BIT,
	ADC_RESOLUTION_10BIT,
	ADC_RESOLUTION_8BIT,
	ADC_RESOLUTION_6BIT
} ADC_Resolution_t;

// ADC Data Alignment definitions
typedef enum{
	ADC_ALIGN_RIGHT,
	ADC_ALIGN_LEFT
} ADC_Align_t;

// Function prototypes for ADC operations

// Initialize ADC with specified resolution and alignment
void MADC_voidInit(ADC_Resolution_t copy_Resolution, ADC_Align_t copy_Align);

// Read ADC channel value (blocking function)
u16 MADC_u16ReadChannel(ADC_Channel_t copy_Channel);

// Start ADC conversion without waiting
void MADC_voidStartConversion(ADC_Channel_t copy_Channel);

// Get ADC conversion result (non-blocking)
u16 MADC_u16GetResult(void);

// Check ADC conversion status
u8 MADC_u8GetConversionStatus(void);

#endif /* MADC_INTERFACE_H_ */