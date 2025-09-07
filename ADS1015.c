/* 
 * File:   ADS1015.h
 * Author: pagun
 *
 * Created on 20 de Março de 2024, 15:12
 */

#include "I2C.h"
#include "ADS1015.h"


void ADS1015_Init(void){
    I2C_Start();
    I2C_Write(0b10010010); //Datasheet address when ADDR in connected to VDD
    I2C_Write(0b00000001); //Address pointer to config register
    I2C_Write(0b10000100); //First data byte to config
    I2C_Write(0b10000011); //Second data byte to config
    I2C_Stop();
}

unsigned int ADS1015_Read_AN0(){
    unsigned char High_byte;
    unsigned char Low_byte;
    I2C_Start();
    I2C_Write(0b10010010); //Datasheet address when ADDR in connected to VDD
    I2C_Write(0b00000001); //Address pointer to config register
    I2C_Write(0b11000100); //First data byte to config
    I2C_Write(0b11100011); //Second data byte to config
    I2C_Stop();
    I2C_Start();
    I2C_Write(0b10010010); //Datasheet address when ADDR in connected to VDD
    I2C_Write(0b00000000); //Address pointer to convert register
    I2C_Restart();
    I2C_Write(0b10010011); //Datasheet address when ADDR in connected to VDD
    High_byte = I2C_Read(1);
    Low_byte = I2C_Read(0);
    I2C_Stop();
    
    return ((High_byte << 8) | Low_byte);
}

unsigned int ADS1015_Read_AN1(){
    unsigned char High_byte;
    unsigned char Low_byte;
    I2C_Start();
    I2C_Write(0b10010010); //Datasheet address when ADDR in connected to VDD
    I2C_Write(0b00000001); //Address pointer to config register
    I2C_Write(0b11010100); //First data byte to config
    I2C_Write(0b11100011); //Second data byte to config
    I2C_Stop();
    I2C_Start();
    I2C_Write(0b10010010); //Datasheet address when ADDR in connected to VDD
    I2C_Write(0b00000000); //Address pointer to convert register
    I2C_Restart();
    I2C_Write(0b10010011); //Datasheet address when ADDR in connected to VDD
    High_byte = I2C_Read(1);
    Low_byte = I2C_Read(0);
    I2C_Stop();
    
    return ((High_byte << 8) | Low_byte);
}

unsigned int ADS1015_Read_AN2(){
    unsigned char High_byte;
    unsigned char Low_byte;
    I2C_Start();
    I2C_Write(0b10010010); //Datasheet address when ADDR in connected to VDD
    I2C_Write(0b00000001); //Address pointer to config register
    I2C_Write(0b11100100); //First data byte to config
    I2C_Write(0b11100011); //Second data byte to config
    I2C_Stop();
    I2C_Start();
    I2C_Write(0b10010010); //Datasheet address when ADDR in connected to VDD
    I2C_Write(0b00000000); //Address pointer to convert register
    I2C_Restart();
    I2C_Write(0b10010011); //Datasheet address when ADDR in connected to VDD
    High_byte = I2C_Read(1);
    Low_byte = I2C_Read(0);
    I2C_Stop();
    
    return ((High_byte << 8) | Low_byte);
}

unsigned int ADS1015_Read_AN3(){
    unsigned char High_byte;
    unsigned char Low_byte;
    I2C_Start();
    I2C_Write(0b10010010); //Datasheet address when ADDR in connected to VDD
    I2C_Write(0b00000001); //Address pointer to config register
    I2C_Write(0b11110100); //First data byte to config
    I2C_Write(0b11100011); //Second data byte to config
    I2C_Stop();
    I2C_Start();
    I2C_Write(0b10010010); //Datasheet address when ADDR in connected to VDD
    I2C_Write(0b00000000); //Address pointer to convert register
    I2C_Restart();
    I2C_Write(0b10010011); //Datasheet address when ADDR in connected to VDD
    High_byte = I2C_Read(1);
    Low_byte = I2C_Read(0);
    I2C_Stop();
    
    return ((High_byte << 8) | Low_byte);
}