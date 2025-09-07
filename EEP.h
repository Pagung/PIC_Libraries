/* 
 * File:   EEP.h
 * Author: pagun
 *
 * Created on 16 de Dezembro de 2023, 08:25
 */

#ifndef EEP_H
#define	EEP_H

void EEPROM_Write_byte(unsigned char address, unsigned char data); //Write a byte in EEPROM memory in a specific address
unsigned char EEPROM_Read_byte(unsigned char address); //Read a byte from EEPROM memory specific address

void EEPROM_Write_array(unsigned char address, unsigned char range, unsigned char *data); //Write a array of bytes in EEPROM memory in a specific address
void EEPROM_Read_array(unsigned char address, unsigned char range, unsigned char *buffer); //Read a array of bytes from EEPROM memory specific address

void EEPROM_Write_int(unsigned char address, unsigned int data); //Write a integer in EEPROM memory in a specific address
unsigned int EEPROM_Read_int(unsigned char address); //Read a integer from EEPROM memory specific address

void EEPROM_Write_float(unsigned char address, unsigned char *data); //Write a float in EEPROM memory in a specific address
float EEPROM_Read_float(unsigned char address); //Read a float from EEPROM memory specific address

#endif	/* EEP_H */