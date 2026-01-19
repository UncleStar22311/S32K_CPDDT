/*
 * ADC_Self.h
 *
 *  Created on: 2021Äê1ÔÂ14ÈÕ
 *      Author: $liangzhixing
 */

#ifndef ADC_SELF_H_
#define ADC_SELF_H_

#include "S32K148.h"


void ADC_init(void);

void convertAdcChan(uint16_t);
uint8_t adc_complete(void);
uint32_t read_adc_chx(void);

//void convertAdcChan12(uint16_t);
//uint8_t adc_complete12(void);
//uint32_t read_adc_chx12(void);

//void convertAdcChan13(uint16_t);
//uint8_t adc_complete13(void);
//uint32_t read_adc_chx13(void);



#endif /* ADC_SELF_H_ */
