/* 
 * File:   SPI.h
 * Author: pagun
 *
 * Created on 21 de Março de 2024, 09:59
 */

#ifndef SPI_H
#define	SPI_H

void SPI_Init(void); //SPI configuration and start
char SPI_Write(unsigned char Data); //Write on SPI buffer
unsigned char SPI_Read(); //Read from SPI buffer

#endif	/* SPI_H */