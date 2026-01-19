/*
 * ADC_Self.c
 *
 *  Created on: 2021年1月14日
 *      Author: $liangzhixing
 */
#include "ADC_Self.h"

void ADC_init(void)  {

  /**使能ADC1的端口初始化、PTA2*0*/   //2021.01.21可以不使能时钟，已经在其他地方使能过了
//  PCC->PCCn[PCC_PORTA_INDEX] |=PCC_PCCn_CGC_MASK;
//  PORTA->PCR[2] = PORT_PCR_MUX(0);   //PTA2复用0功能为SE0

  /*ADC触发选择  adc_trgsel*/
  PCC->PCCn[PCC_ADC1_INDEX] &=~ PCC_PCCn_CGC_MASK;  /* Disable clock to change PCS */
  PCC->PCCn[PCC_ADC1_INDEX] |= PCC_PCCn_PCS(1);     /* PCS=1: Select SOSCDIV2 */
  PCC->PCCn[PCC_ADC1_INDEX] |= PCC_PCCn_CGC_MASK;   /* Enable bus clock in ADC */

  ADC1->SC1[0] =0x00001F;         /* ADCH=1F: Module is disabled for conversions*/
                                  /* AIEN=0: Interrupts are disabled
                                   *       : 0b - Conversion complete interrupt is disabled.
                                   * */

  ADC1->CFG1 = 0x000000004;       /* ADICLK=0: Input clk=ALTCLK1=SOSCDIV2 */
                                  /* ADIV=0: Prescaler=1 */
                                  /* MODE=1: 12-bit conversion */

  ADC1->CFG2 = 0x00000000C;       /* SMPLTS=12(default): sample time is 13 ADC clks */
  ADC1->SC2 = 0x00000000;         /* ADTRG=0: SW trigger */

                                  /* ACFE,ACFGT,ACREN=0: Compare func disabled */
                                  /* DMAEN=0: DMA disabled */
                                  /* REFSEL=0: Voltage reference pins= VREFH, VREEFL */

  ADC1->SC3 = 0x00000000;         /* CAL=0: Do not start calibration sequence */
                                  /* ADCO=0: One conversion performed */
                                  /* AVGE,AVGS=0: HW average function disabled */
}


void convertAdcChan(uint16_t adcChan) {   /* For SW trigger mode, SC1[0] is used */
  ADC1->SC1[0]&=~ADC_SC1_ADCH_MASK;	      /* Clear prior ADCH bits */
  ADC1->SC1[0] = ADC_SC1_ADCH(adcChan);   /* Initiate Conversion*/
}


uint8_t adc_complete(void)  {
  return ((ADC1->SC1[0] & ADC_SC1_COCO_MASK)>>ADC_SC1_COCO_SHIFT); /* Wait for completion */
}


uint32_t read_adc_chx(void)  {
  uint16_t adc_result=0;
  adc_result=ADC1->R[0];      /* For SW trigger mode, R[0] is used */
  return  (uint32_t) ((5000*adc_result)/0xFFF); /* Convert result to mv for 0-5V range */
}

/*时间：2021.01.21
 *内容：调试完成AD可以采集到
 *问题：之前的板子空引脚还能采集到1500
 * ***/

//convertAdcChan(2);
//while(adc_complete()==0){}
//adcResultInMv_pot = read_adc_chx();
//SEGGER_RTT_printf(0,"adcResultInMv_pot! %d\n\n",adcResultInMv_pot);  //空采集1.2 12V采集1.8左右 24采集 2.5

