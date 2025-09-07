/* 
 * File:   SPI.h
 * Author: pagun
 *
 * Created on 21 de Março de 2024, 10:11
 */


#include <xc.h>
#include "config.h"
#include "EUSART.h"
#include "SPI.h"

//Pins definition
#define SPI_SDO_TRIS TRISCbits.TRISC5 //SDO pin TRIS address
#define SPI_SDO_PORT PORTCbits.RC5 //SDO pin PORT address

#define SPI_SDI_TRIS TRISCbits.TRISC4 //SDI pin TRIS address
#define SPI_SDI_PORT PORTCbits.RC4 //SDI pin PORT address

#define SPI_SCK_TRIS TRISCbits.TRISC3 //SCK pin TRIS address
#define SPI_SCK_PORT PORTCbits.RC3 //SCK pin PORT address

void SPI_Init(void){
    //Pins Configurations
    //Master Input Slave Output (SDO)
    SPI_SDO_TRIS = 0b0; //SDO pin as OUTPUT
    SPI_SDO_PORT = 0b0; //SDO pin OFF
    
    //Master Input Slave Output (SDI)
    SPI_SDI_TRIS = 0b1; //SDI pin as INPUT
    SPI_SDI_PORT = 0b0; //SDI pin OFF
    
    //Serial Clock (SCK)
    SPI_SCK_TRIS = 0b0; //ACK pin as OUTPUT
    SPI_SCK_PORT = 0b0; //SCK pin OFF
    
    //SPI Peripheral Configuration
    SSPSTATbits.SMP = 0b0; //Input data sampled at middle of data output time
    SSPSTATbits.CKE = 0b1; //Data transmitted on rising edge of SCK
    
    SSPCONbits.WCOL = 0b0; //No collision indicator
    SSPCONbits.SSPOV = 0b0; //No overflow indicator
    SSPCONbits.CKP = 0b0; //Idle state for clock is a low level   
    SSPCONbits.SSPM = 0b0000; //SPI in master mode, clock Fosc/4
    SSPCONbits.SSPEN = 0b1; // Enables serial port and configures SCK, SDO, SDI and SS as the source of the serial port pins
    
        __delay_ms(1000);
    EUSART_Str("SPI Init\r\n");
    __delay_ms(1000);
}


char SPI_Write(unsigned char Data){
    unsigned char temp = SSPBUF; //Read SSPBUF to erase it
    PIR1bits.SSPIF = 0b0; //Clear interruption flag
    SSPCONbits.WCOL = 0b0; //Clear collision flag
    SSPBUF = Data; //Load and send Data by SPI
    
    if(SSPCONbits.WCOL){ //If a collision occurs during transmission
        return (-1); //Return -1 = Fail
    }else{
        while(!SSPSTATbits.BF); //Wait transmission ends
    }
    return (0); //Return 0 = Success
}

unsigned char SPI_Read(){
    unsigned char temp = SSPBUF; //Read SSPBUF to erase it
    PIR1bits.SSPIF = 0b0; //Clear interruption flag
    SSPBUF = 0b00000000; //Load a zero dummy data and send by SPI to read
    while(!SSPSTATbits.BF); //Wait buffer full with received byte
    return (SSPBUF); //Return buffer
}