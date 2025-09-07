/* 
 * File:   PCF8574.h
 * Author: pagun
 *
 * Created on 20 de Março de 2024, 12:40
 */
#include "config.h"
#include "PCF8574.h"
#include "I2C.h"

void PCF8574_IO(unsigned char Byte){
    I2C_Start(); //Start I2C communication
    I2C_Write(0x4E); //Send PCF address + R/W byte. (0x20 << 1 = 0x40)
    __delay_us(85); //Defined by test
    I2C_Write(Byte); //Send byte to PCF port
    I2C_Stop(); //Stop I2C communication
}