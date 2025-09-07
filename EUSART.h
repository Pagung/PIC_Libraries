/* 
 * File:   EUSART.h
 * Author: pagun
 *
 * Created on 21 de Janeiro de 2024, 11:10
 */

#ifndef EUSART_H
#define	EUSART_H

void EUSART_Init(unsigned long baud); //Configure serial transmission and reception
void EUSART_Chr(char C); //Send Byte by Serial
void EUSART_Str(char *str); //Send String by Serial
#endif	/* EUSART_H */

