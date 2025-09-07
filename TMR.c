/* 
 * File:   TMR.h
 * Author: pagun
 *
 * Created on 3 de Outubro de 2023, 11:27
 */

#include <xc.h>
#include "TMR.h"

/////////////////////////////// TIMER 0 ////////////////////////////////////////

void TMR0_Init(char mode) { //Config TIMER 0 as specified mode (0 = TMR / 1 = CNT)
    switch (mode) { //Mode selection
        case 0:
        { //TMR0 as a timer
            T0CONbits.TMR0ON = 0b0; //TMR0 Stopped
            T0CONbits.T08BIT = 0b0; //16-bit mode
            T0CONbits.T0CS = 0b0; //Internal cycle clock
            T0CONbits.T0SE = 0b0; //Increment on low-to-hight transition
            T0CONbits.PSA = 0b0; //Enable prescaler
            T0CONbits.T0PS = 0b110; //1:128 prescale value
            INTCONbits.TMR0IF = 0b0; //Clean TMR0 overflow flag
            TMR0H = 0x00; //Reset preload
            TMR0L = 0x00; //Reset preload
            break;
        }
        case 1:
        { //TMR0 as a counter
            T0CONbits.TMR0ON = 0b0; //TMR0 Stopped
            T0CONbits.T08BIT = 0b0; //16-bit mode
            T0CONbits.T0CS = 0b1; //External cycle clock (T0CKI pin)
            T0CONbits.T0SE = 0b1; //Increment on high-to-low transition
            T0CONbits.PSA = 0b1; //Disable prescaler
            T0CONbits.T0PS = 0b000; //1:2 prescale value (Not used in counter mode)
            INTCONbits.TMR0IF = 0b0; //Clean TMR0 overflow flag
            TMR0H = 0x00; //Reset preload
            TMR0L = 0x00; //Reset preload
            TRISAbits.TRISA4 = 1; //Set T0CKI pin as INPUT
            PORTAbits.RA4 = 1; //Set T0CKI pin as HIGH
            break;
        }
    }
}

void TMR0_Start(unsigned char tmr0h, unsigned char tmr0l) { //Enable TMR0 with preload
    TMR0H = tmr0h; //Set preload
    TMR0L = tmr0l; //Set preload
    INTCONbits.TMR0IF = 0b0; //Clean TMR0 overflow flag
    T0CONbits.TMR0ON = 0b1; //Enable Timer 0
}

void TMR0_Stop(void) { //Disable TMR0
    TMR0H = 0x00; //Reset preload
    TMR0L = 0x00; //Reset preload
    INTCONbits.TMR0IF = 0b0; //Clean TMR0 overflow flag
    T0CONbits.TMR0ON = 0b0; //Disable Timer 0
}

/////////////////////////////// TIMER 1 ////////////////////////////////////////

void TMR1_Init(char mode) { //Config TIMER 1 as specified mode (0 = TMR / 1 = CNT)
    switch (mode) { //Mode selection
        case 0:
        { //TMR1 as a timer
            T1CONbits.RD16 = 0b1; //16-bit mode
            T1CONbits.T1RUN = 0b0; // TMR1 CLK is not from TMR1 OSC
            T1CONbits.T1CKPS = 0b01; //1:2 prescaler
            T1CONbits.T1OSCEN = 0b0; //TMR1 OSC is OFF
            T1CONbits.T1SYNC = 0b0; //Do not sync external clocl
            T1CONbits.TMR1CS = 0b0; //TMR1 in mode Timer (Fosc/4)
            T1CONbits.TMR1ON = 0b0; //TMR1 OFF
            TMR1H = 0x00; //Reset preload
            TMR1L = 0x00; //Reset preload
            break;
        }
        case 1:
        { //TMR1 as a counter
            T1CONbits.RD16 = 0b1; //16-bit mode
            T1CONbits.T1RUN = 0b0; // TMR1 CLK is not from TMR1 OSC
            T1CONbits.T1CKPS = 0b01; //1:2 prescaler
            T1CONbits.T1OSCEN = 0b0; //TMR1 OSC is OFF
            T1CONbits.T1SYNC = 0b0; //Do not sync external clock
            T1CONbits.TMR1CS = 0b1; //TMR1 in mode counter
            T1CONbits.TMR1ON = 0b0; //TMR1 OFF
            TMR1H = 0x00; //Reset preload
            TMR1L = 0x00; //Reset preload
            TRISCbits.TRISC0 = 1; //Set T13CKI pin as INPUT
            PORTCbits.RC0 = 1; //Set T13CKI pin as HIGH
            break;
        }
    }
}

void TMR1_Start(unsigned char tmr1h, unsigned char tmr1l) { //Enable TMR1 with preload
    TMR1H = tmr1h; //Set preload
    TMR1L = tmr1l; //Set preload
    PIR1bits.TMR1IF = 0b0; //Clean TMR1 overflow flag
    T1CONbits.TMR1ON = 0b1; //Enable Timer 1
}

void TMR1_Stop(void) { //Disable TMR1
    TMR1H = 0x00; //Reset preload
    TMR1L = 0x00; //Reset preload
    PIR1bits.TMR1IF = 0b0; //Clean TMR1 overflow flag
    T1CONbits.TMR1ON = 0b0; //Disable Timer 1
}

/////////////////////////////// TIMER 2 ////////////////////////////////////////

void TMR2_Init(void) { //Config TIMER 2 as specified mode (0 = TMR / 1 = CNT)
    T2CONbits.T2OUTPS = 0b1111; //1:16 Postscaler
    T2CONbits.TMR2ON = 0b0; //TMR2 OFF
    T2CONbits.T2CKPS = 0b11; //1:16 Prescaler
    TMR2 = 0x00; //Reset preload
}

void TMR2_Start(unsigned char pr2) { //Enable TMR2 with preload
    PR2 = pr2; //Set preload
    PIR1bits.TMR2IF = 0b0; //Clean TMR2 overflow flag
    T2CONbits.TMR2ON = 0b1; //Enable Timer 2
}

void TMR2_Stop(void) { //Disable TMR1
    TMR2 = 0x00; //Reset preload
    PIR1bits.TMR2IF = 0b0; //Clean TMR2 overflow flag
    T2CONbits.TMR2ON = 0b0; //Disable Timer 1
}