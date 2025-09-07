/* 
 * File:   ADS1110.h
 * Author: pagun
 *
 * Created on 20 de Março de 2024, 13:49
 */

#include "I2C.h"
#include "ADS1110.h"


void ADS1110_Init(void){
    I2C_Start();
    I2C_Write(0b10010000);
    I2C_Write(0x8C); //Deafult 0x8C by datasheet
    I2C_Stop();
}

unsigned int ADS1110_Read(){
    unsigned char High_byte;
    unsigned char Low_byte;
    
    I2C_Start();
    I2C_Write(0b10010001);
    High_byte = I2C_Read(1);
    Low_byte = I2C_Read(0);
    I2C_Stop();
    
    return ((High_byte << 8) | Low_byte);
}