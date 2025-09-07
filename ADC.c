#include <xc.h>
#include "config.h"
#include "ADC.h"

void ADC_Init(unsigned char ChannelCount){ //Configure ADC module
    ADCON0bits.CHS = 0b0000; //Select Channel 0 as default
    ADCON0bits.GO_DONE = 0b0; //Not starts a conversion
    ADCON0bits.ADON = 0b1; //ADC module enable
    
    ADCON1bits.VCFG1 = 0b0; //GND as negative reference
    ADCON1bits.VCFG0 = 0b0; //VDD as positive reference
    switch(ChannelCount){
        case 0:{
        ADCON1bits.PCFG = 0b1111; //All analog channels as digital I/O
        break;
        }
        case 1:{
        TRISAbits.RA0 = 1; //Config pin RA0 as INPUT
        ADCON1bits.PCFG = 0b1110; //Only AN0 as analogic input
        break;
        }
        case 2:{
        TRISAbits.RA0 = 1; //Config pin RA0/AN0 as INPUT
        TRISAbits.RA1 = 1; //Config pin RA1/RA1 as INPUT
        ADCON1bits.PCFG = 0b1101; //AN0 and AN1 as analogic input
        break;
        }
        case 3:{
        TRISAbits.RA0 = 1; //Config pin RA0/AN0 as INPUT
        TRISAbits.RA1 = 1; //Config pin RA1/RA1 as INPUT
        TRISAbits.RA2 = 1; //Config pin RA2/AN2 as INPUT
        ADCON1bits.PCFG = 0b1100; //AN0, AN1 and AN2 as analogic input
        break;
        }
    }
    ADCON2bits.ADFM = 0b1; //Right justified format
    ADCON2bits.ACQT = 0b101; //12 TAD
    ADCON2bits.ADCS = 0b101; //20MHz / 16 = 0.8us (Min. to 18F4520 is 7us)
}

int ADC_Read(unsigned char Channel){ //Start conversion and return ADC result
    switch(Channel){ //Channel select
        case 0:{ //Channel AN0
            ADCON0bits.CHS = 0b0000; //Select channel AN0
            ADCON0bits.GO_DONE = 1; //Starts ADC conversion
            while(ADCON0bits.GO_DONE == 1); //Wait until conversion finish
            break;
        }
        case 1:{ //Channel AN1
            ADCON0bits.CHS = 0b0001; //Select channel AN1
            ADCON0bits.GO_DONE = 1; //Starts ADC conversion
            while(ADCON0bits.GO_DONE == 1); //Wait until conversion finish
            break;
        }
        case 2:{ //Channel AN2
            ADCON0bits.CHS = 0b0010; //Select channel AN2
            ADCON0bits.GO_DONE = 1; //Starts ADC conversion
            while(ADCON0bits.GO_DONE == 1); //Wait until conversion finish
            break;
        }
    }
    return ((ADRESH << 8) | ADRESL); //Return ADC conversion results
}