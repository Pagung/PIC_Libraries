/* 
 * File:   I2C.h
 * Author: pagun
 *
 * Created on 17 de Fevereiro de 2024, 18:24
 */

#include <xc.h>
#include "config.h"
#include "I2C.h"

void I2C_Init(void){
    SSPADD = ((_XTAL_FREQ / 100000 / 4) - 1); //Load baud rate value in SSPADD
    SSPSTATbits.SMP = 1; //Standard speed enable (100KHz)
    SSPCON1bits.SSPEN = 1; //Enable I2C port and configure the SDA and SCL pins
    SSPCON1bits.SSPM = 0b1000; //I2C Master Mode
}

void I2C_Wait(void){
    while(SSPSTATbits.R_W == 1); //Wait I2C bus release
    while(SSPCON2 & 0x1F); //Update flags to IDLE mode (Atualizar isso aqui para os nomes dos bits com operador ou (|)
}

void I2C_Start(void){
    SSPCON2bits.SEN = 1; //Start bit ENABLE
    while(SSPCON2bits.SEN == 1); //Wait end of start cycle
}

void I2C_Restart(void){
    SSPCON2bits.RSEN = 1; //Restart bit ENABLE
    while(SSPCON2bits.RSEN == 1); //Wait end of restart cycle
}

void I2C_Stop(void){
    SSPCON2bits.PEN = 1; //Stop bit ENABLE
    while(SSPCON2bits.PEN == 1); //Wait end of stop cycle
}


void I2C_Write(unsigned char data){
    SSPBUF = data; //Send Data/Address by I2C bus
    while(SSPSTATbits.R_W == 1); //Wait transmit end
    while(SSPCON2bits.ACKSTAT); //Wait ACK from slave (HIGH CHANCE OF CODE BRICK. NEEDS TO INCLUDE A TIME OUT FUNCTION HERE)
}

unsigned char I2C_Read(unsigned char ACK){
    unsigned char data;
    
    SSPCON2bits.RCEN = 1; //Reception enable bit
    while(SSPCON2bits.RCEN == 1); //Wait for reception end
    
    data = SSPBUF; //Read reception buffer
    
    while(SSPSTATbits.R_W == 1); //Wait the end of all operations
    while(SSPCON2bits.ACKSTAT == 1); //Wait ACK from slave
    
    if(ACK == 1){ //Verify the ACK value guiven by user
        I2C_ACK();  //If ACK is 1, proceed with the readings
    }else{
        I2C_NACK(); //If ACK is 0, end the read process
    }
    
    return(data); //Return the data read from I2C
}

void I2C_ACK(void){
    SSPCON2bits.ACKDT = 0; //Acknoledge data bit 0 = ACK
    SSPCON2bits.ACKEN = 1; //Send ACK to slave
    while(SSPCON2bits.ACKEN == 1); //Wait for the end of ACK cycle
}

void I2C_NACK(void){
    SSPCON2bits.ACKDT = 1; //Non acknoledge data bit 1 = NACK
    SSPCON2bits.ACKEN = 1; //Send NACK to slave
    while(SSPCON2bits.ACKEN == 1); //Wait for the end of NACK cycle
}