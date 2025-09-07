/* 
 * File:   INT.h
 * Author: pagun
 *
 * Created on 4 de Outubro de 2023, 13:15
 */

#include <xc.h>
#include "INT.h"

void INT_Enable(void){ //Enable global interrupts
    INTCONbits.GIEH = 0b1; //Interrupts enable / High priority enable
    INTCONbits.GIEL = 0b1; //Low priority enable
    RCONbits.IPEN = 0b1; //2 levels priority enable  
}

void TMR0_Int(void){ //Enable TMR0 interrupt
    INTCONbits.TMR0IF = 0; //Clean TMR0 overflow flag
    INTCON2bits.TMR0IP = 1; //Define as high priority interrupt
    INTCONbits.TMR0IE = 1; //Enable TMR0 interrupt
}

void TMR1_Int(void){ //Enable TMR1 interrupt
    PIR1bits.TMR1IF = 0; //Clear TMR1 overflow flag
    IPR1bits.TMR1IP = 0; //Define as low priority interrupt
    PIE1bits.TMR1IE = 1; //Enable TMR1 interrupt
}

void ADC_Int(void){ //Enable ADC interrupt
    PIR1bits.ADIF = 0b0; //Clear ADC interrupt flag
    IPR1bits.ADIP = 0b0; //Define as low priority
    PIE1bits.ADIE = 0b1; //Enable ADC interrupt
}

void EXT_Int(unsigned char channel){
    switch(channel){
        case 0:{
            INTCONbits.INT0IF = 0b0; //Clear EXT0 interrupt flag
            //             IP = Not used  for INT0, always high priority
            INTCONbits.INT0IE = 0b1; //Enable EXT0 interrupt
            INTCON2bits.INTEDG0 = 0b1; //low-to-high edge
            TRISBbits.RB0 = 0b1; //INT0 pin as INPUT
            PORTBbits.RB0 = 0b1; //INT0 pin as HIGH
            break;
        }
        case 1:{
            INTCON3bits.INT1IF = 0b0; //Clear EXT1 interrupt flag
            INTCON3bits.INT1IP = 0b0; //Define as low priority
            INTCON3bits.INT1IE = 0b1; //Enable INT1 interrupt       
            INTCON2bits.INTEDG1 = 0b0; //high-to-low edge
            TRISBbits.RB1 = 0b1; //INT1 pin as INPUT
            PORTBbits.RB1 = 0b1; //INT1 pin as HIGH
            break;
        }
        case 2:{
            INTCON3bits.INT2IF = 0b0; //Clear EXT2 interrupt flag
            INTCON3bits.INT2IP = 0b1; //Define as high priority
            INTCON3bits.INT2IE = 0b1; //Enable INT2 interrupt       
            INTCON2bits.INTEDG2 = 0b0; //high-to-low edge
            TRISBbits.RB2 = 0b1; //INT2 pin as INPUT
            PORTBbits.RB2 = 0b1; //INT2 pin as HIGH
            break;
        }
    }    
}

void CCP1_Int(void){
    PIR1bits.CCP1IF = 0b0; //Clear CCP1 interrupt flag
    IPR1bits.CCP1IP = 0b0; //Define as low priority
    PIE1bits.CCP1IE = 0b1; //Enable CCP1 interrupt       
}

void HLVD_Int(void){
    PIR2bits.HLVDIF = 0b0; //Clear HLVD interrupt flag
    IPR2bits.HLVDIP = 0b1; //Define as high priority
    PIE2bits.HLVDIE = 0b1; //Enable HLVD interrupt
}

void EUSART_Int(void){
    PIR1bits.RCIF = 0b0; //Clear EUSART interrupt flag
    IPR1bits.RCIP = 0b1; //Define as high priority
    PIE1bits.RCIE = 0b1; //Enable EUSART interrupt
}