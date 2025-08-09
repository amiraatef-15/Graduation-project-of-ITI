#ifndef MADC_PRIVATE_H_
#define MADC_PRIVATE_H_

#define ADC1_BASE_ADDRESS     (0x40012000)

typedef struct {
    u32 SR;
    u32 CR1;
    u32 CR2;
    u32 SMPR1;
    u32 SMPR2;
    u32 JOFR1;
    u32 JOFR2;
    u32 JOFR3;
    u32 JOFR4;
    u32 HTR;
    u32 LTR;
    u32 SQR1;
    u32 SQR2;
    u32 SQR3;
    u32 JSQR;
    u32 JDR1;
    u32 JDR2;
    u32 JDR3;
    u32 JDR4;
    u32 DR;
} ADC_t;

#define ADC1 ((volatile ADC_t*)ADC1_BASE_ADDRESS)

/* CR1 bits */
#define ADC_RES_BIT24 24
#define ADC_RES_BIT25 25

/* CR2 bits */
#define ADC_ADON      0
#define ADC_SWSTART   30
#define ADC_EOC       1

/* Sample time definitions */
#define ADC_SAMPLE_CYCLES_3   0x0
#define ADC_SAMPLE_CYCLES_15  0x1
#define ADC_SAMPLE_CYCLES_28  0x2
#define ADC_SAMPLE_CYCLES_56  0x3
#define ADC_SAMPLE_CYCLES_84  0x4
#define ADC_SAMPLE_CYCLES_112 0x5
#define ADC_SAMPLE_CYCLES_144 0x6
#define ADC_SAMPLE_CYCLES_480 0x7

#endif /* MADC_PRIVATE_H_ */