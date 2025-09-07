/* 
 * File:   I2C.h
 * Author: pagun
 *
 * Created on 17 de Fevereiro de 2024, 18:16
 */

#ifndef I2C_H
#define	I2C_H

void I2C_Init(void);

void I2C_Wait(void);

void I2C_Start(void);

void I2C_Restart(void);

void I2C_Write(unsigned char data);

void I2C_Stop(void);

unsigned char I2C_Read(unsigned char ACK);

void I2C_ACK(void);

void I2C_NACK(void);
#endif	/* I2C_H */

