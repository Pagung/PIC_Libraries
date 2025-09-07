/* 
 * File:   EUSART.h
 * Author: pagun
 *
 * Created on 21 de Janeiro de 2024, 11:26
 */

#include <xc.h>
#include "config.h"
#include "EUSART.h"


void EUSART_Init(unsigned long baud){ //Configure serial transmission and reception
    //Baud rate configuration
    BRGH = 0b0; //low speed mode enable
    BRG16 = 0b0; //8-bit mode enable
    SPBRG = (((_XTAL_FREQ/baud) / 64) - 1); //Math defined by data sheet according BRGH = 0 and BRG16 = 0
    SPBRGH = 0x00; //Not used for 8-bit mode

    TXSTAbits.SYNC = 0b0; //Asynchronous mode    
    
    TXSTAbits.TXEN = 0b1; //Enable serial data transmit
    RCSTAbits.CREN = 0b1; //Enable serial data receive
    
    TRISCbits.TRISC6 = 0; //RX pin as output
    TRISCbits.TRISC7 = 1; //TX pin as input
    
    TXREG = 0x00; //Clear TX buffer
    RCREG = 0x00; //Clear RX buffer
    
    RCSTAbits.SPEN = 0b1; //serial port enable
}

void EUSART_Chr(char C){ //Send Byte by Serial
    while(!TRMT); //Wait last transmit 
    TXREG = C; //Send byte
}

void EUSART_Str(char *str){ //Send String by Serial
    while(*str != '\0'){
        EUSART_Chr(*str);
        str++;                
    }
}