/* 
 * File:   ADC.h
 * Author: pagun
 *
 * Created on 2 de Outubro de 2023, 09:11
 */

#ifndef ADC_H
#define	ADC_H

void ADC_Init(unsigned char ChannelCount); //Configure ADC module
int ADC_Read(unsigned char Channel); //Start conversion and return ADC result

#endif	/* ADC_H */