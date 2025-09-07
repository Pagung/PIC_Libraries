/* 
 * File:   EEP.c
 * Author: pagun
 *
 * Created on 16 de Dezembro de 2023, 08:20
 */

#include <xc.h>
#include "EEP.h"

void EEPROM_Write_byte(unsigned char address, unsigned char data) { //Write a byte in EEPROM memory in a specific address
    unsigned char STATUS_GIE = 0; //Storage the status of General Interrupt Enable register

    EEADR = address; //Load address where data will be write
    EEDATA = data; //Load data to be write

    EECON1bits.EEPGD = 0; //Change focus from FLASH to EEPROM memory
    EECON1bits.CFGS = 0; //Alow to access EEPROM controls
    EECON1bits.WREN = 1; //Enable EEPROM write mode

    STATUS_GIE = INTCONbits.GIEH; //Save current Interrupt Enable bit status 
    INTCONbits.GIEH = 0; //Disable all interruptions

    EECON2 = 0x55; //Value required by data sheet to write process
    EECON2 = 0xAA; //Value required by data sheet to write process

    EECON1bits.WR = 1; //Start write process
    while (EECON1bits.WR == 1); //Wait write process is done

    EECON1bits.WREN = 0; //Disable EEPRON write mode

    INTCONbits.GIEH = STATUS_GIE; //Re-load last Interrupt Enable bit status
}

unsigned char EEPROM_Read_byte(unsigned char address) { //Read a byte from EEPROM memory specific address
    unsigned char STATUS_GIE = 0; //Storage the status of General Interrupt Enable register

    EEADR = address; //Load address where data will be read
    EECON1bits.EEPGD = 0; //Change focus from FLASH to EEPROM memory
    EECON1bits.CFGS = 0; //Alow to access EEPROM controls

    STATUS_GIE = INTCONbits.GIEH; //Save current Interrupt Enable bit status 
    INTCONbits.GIEH = 0; //Disable all interruptions

    EECON1bits.RD = 1; //Start read process

    Nop(); //Recommended by data sheet to wait 2 operations cycles
    Nop(); //before read EEDATA register

    INTCONbits.GIEH = STATUS_GIE; //Re-load last Interrupt Enable bit status
    
    return EEDATA; //Return read value    
}

void EEPROM_Write_int(unsigned char address, unsigned int data) { //Write a integer in EEPROM memory in a specific address    
    EEPROM_Write_byte(address, (char) data); //Storage first char of the integer
    EEPROM_Write_byte(address + 1, (char) (data >> 8)); //Storage second char of the integer
}

unsigned int EEPROM_Read_int(unsigned char address) { //Read a integer from EEPROM memory specific address
    union DataInt{ //Storage in the same memory address 2 bytes to build 1 integer
        unsigned char dataBytes[2]; //Storage 2 bytes
        unsigned int dataInt; //Storage 1 integer
    }ResultInt; //Union initialization
    
    ResultInt.dataBytes[0] = EEPROM_Read_byte(address); //Load first byte to position 0 in dataBytes
    ResultInt.dataBytes[1] = EEPROM_Read_byte(address + 1); //Load second byte to position 1 in dataBytes
    
    return ResultInt.dataInt; //Return a integer builded from 2 bytes loaded in dataBytes
}

void EEPROM_Write_array(unsigned char address, unsigned char range, unsigned char *data) { //Write a array of bytes in EEPROM memory in a specific address    
    unsigned char count; //Control variable
    for(count = 0; count < range; count++) { //While we have bytes in the range to write
        EEPROM_Write_byte(address + count, *data); //Write byte in address + actual position
        data++; //Increments pointer position to next write
    }
}

void EEPROM_Read_array(unsigned char address, unsigned char range, unsigned char *buffer) { //Read a array of bytes from EEPROM memory specific address
    unsigned char count; //Control variable
    for(count = 0; count < range; ++count){ //While we have bytes in the range to read
        *buffer = EEPROM_Read_byte(address + count); //Read byte in address + actual position
        ++buffer; //Increments pointer position to next read
    }
}

void EEPROM_Write_float(unsigned char address, unsigned char *data){ //Write a byte in EEPROM memory in a specific address
    EEPROM_Write_array(address, 4, data); //Write bytes in actual address + 3 positions
}

float EEPROM_Read_float(unsigned char address){ //Read a float from EEPROM memory specific address
    union DataFloat{ //Storage in the same memory address 4 bytes to build 1 float
        unsigned char dataBytes[4]; //Storage 4 bytes
        float dataFloat; //Storage 1 float
    }ResultFloat; //Union initialization
    
    ResultFloat.dataBytes[0] = EEPROM_Read_byte(address); //Load first byte to position 0 in dataBytes
    ResultFloat.dataBytes[1] = EEPROM_Read_byte(address + 1); //Load second byte to position 1 in dataBytes
    ResultFloat.dataBytes[2] = EEPROM_Read_byte(address + 2); //Load third byte to position 2 in dataBytes
    ResultFloat.dataBytes[3] = EEPROM_Read_byte(address + 3); //Load fourth byte to position 3 in dataBytes
    
    return ResultFloat.dataFloat; //Return a float builded from 4 bytes loaded in dataBytes
}