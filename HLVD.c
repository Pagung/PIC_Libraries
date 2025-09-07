/* 
 * File:   HLVD.h
 * Author: pagun
 *
 * Created on 20 de Janeiro de 2024, 09:07
 */

#include <xc.h>
#include "HLVD.h"

void HLVD_Init(void){ //Configure HLVD module
    HLVDCONbits.VDIRMAG = 0b0; //Event occurs when power fall below trip point
    HLVDCONbits.IRVST = 0b1; //Interrupt will be generated at the specific voltage range
    HLVDCONbits.HLVDEN = 0b1; //Enable HLVD module
    HLVDCONbits.HLVDL = 0b0101; /*  Config           Min  Typ  Max
                                    HLVD<3:0> = 0000 2.06 2.17 2.28 V
                                    HLVD<3:0> = 0001 2.12 2.23 2.34 V
                                    HLVD<3:0> = 0010 2.24 2.36 2.48 V
                                    HLVD<3:0> = 0011 2.32 2.44 2.56 V
                                    HLVD<3:0> = 0100 2.47 2.60 2.73 V
                                    HLVD<3:0> = 0101 2.65 2.79 2.93 V
                                    HLVD<3:0> = 0110 2.74 2.89 3.04 V
                                    HLVD<3:0> = 0111 2.96 3.12 3.28 V
                                    HLVD<3:0> = 1000 3.22 3.39 3.56 V
                                    HLVD<3:0> = 1001 3.37 3.55 3.73 V
                                    HLVD<3:0> = 1010 3.52 3.71 3.90 V
                                    HLVD<3:0> = 1011 3.70 3.90 4.10 V
                                    HLVD<3:0> = 1100 3.90 4.11 4.32 V
                                    HLVD<3:0> = 1101 4.11 4.33 4.55 V
                                    HLVD<3:0> = 1110 4.36 4.59 4.82 V   */
}