/* 
 * File:   CCP.h
 * Author: pagun
 *
 * Created on 5 de Outubro de 2023, 10:43
 */

#include <xc.h>

void CCP1_Init(unsigned char mode){
    switch(mode){
        case 0:{ //Compare mode
            CCP1CON = 0x00; //Datasheet recommends clear register before use
            CCP1CONbits.DC1B = 0b00; //Not used for Compare mode
            CCP1CONbits.CCP1M = 0b0111; //Capture mode: 16 samples
            TRISCbits.TRISC2 = 0b1; //CCP1 pin config as INPUT
            PORTCbits.RC2 = 0b1; //CCP1 pin config as HIGH
            break;
        }
    }
}