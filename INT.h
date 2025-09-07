/* 
 * File:   INT.h
 * Author: pagun
 *
 * Created on 4 de Outubro de 2023, 13:13
 */

#ifndef INT_H
#define	INT_H

void INT_Enable(void); //Enable global interrupts
void TMR0_Int(void); //Enable TMR0 interrupt
void TMR1_Int(void); //Enable TMR1 interrupt
void ADC_Int(void); //Enable ADC interrupt
void EXT_Int(unsigned char channel); //Enable EXT interrupt in specific channel
void CCP1_Int(void); //Enable CCP1 interrupt
void HLVD_Int(void); //Enable HLVD interrupt
void EUSART_Int(void); //Enable EUSART interrupt
#endif	/* INT_H */