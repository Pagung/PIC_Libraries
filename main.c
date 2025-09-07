/*
 * File:   main.c
 * Author: pagun
 *
 * Created on 16 de Setembro de 2023, 13:42
 */


#include <xc.h>
#include <stdio.h>
#include "config.h"
#include "ADC.h"
#include "LCD20X4.h"

#define BUZZER PORTCbits.RC1

unsigned char LCDBuffer[16];
unsigned int A0;
//void __interrupt(__high_priority) HPInt(void) {
//}
//
//void __interrupt(__low_priority) LPInt(void) {
//}

void main(void) {
    ADC_Init(0); //Disable all analog channels
    LCD20X4_Init();
    __delay_ms(1000);
    LCD20X4_Str(1,3, "2004 LCD LIB");
    TRISCbits.TRISC1 = 0; //C1 as output BUZZER
    BUZZER = 0; //BUZZER OFF
    
    while (1) {
    }
    return;
}