/* 
 * File:   TMR.h
 * Author: pagun
 *
 * Created on 3 de Outubro de 2023, 11:24
 */

#ifndef TMR_H
#define	TMR_H

void TMR0_Init(char mode); //Config TIMER 0 as specified mode (0 = TMR / 1 = CNT)
void TMR0_Start(unsigned char tmrh,unsigned char tmrl); //Enable TMR0 with preload
void TMR0_Stop(void); //Disable TMR0

void TMR1_Init(char mode); //Config TIMER 1 as specified mode (0 = TMR / 1 = CNT)
void TMR1_Start(unsigned char tmrh,unsigned char tmrl); //Enable TMR1 with preload
void TMR1_Stop(void); //Disable TMR1

void TMR2_Init(void); //Config TIMER 2
void TMR2_Start(unsigned char pr2); //Enable TMR2 with max period
void TMR3_Stop(void); //Disable TMR2

#endif	/* TMR_H */