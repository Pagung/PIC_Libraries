/* 
 * File:   LCD16X2_I2C_I2C.h
 * Author: pagun
 *
 * Created on 2 de Março de 2024, 11:57
 */

#include "LCD16X2_I2C.h"
#include "I2C.h"
#include "PCF8574.h"
#include "config.h"

void LCD16X2_I2C_Send(unsigned char Byte, unsigned char RS){
    switch(RS){ //Verify if the RS is 0 or 1
        case 0: //If 0, its a command
            PCF8574_IO((Byte & 0xF0) | 0x0C); //Send tbe MSB with the Blackligh ON, Enable ON, RS and RW OFF
            PCF8574_IO((Byte & 0xF0) | 0x08); //Same but with Enable OFF
            PCF8574_IO((Byte & 0x0F) << 4 | 0x0C); //Send tbe LSB with the Blackligh ON, Enable ON, RS and RW OFF
            PCF8574_IO((Byte & 0x0F) << 4 | 0x08); //Same but with Enable OFF
            break;
        
        case 1:
            PCF8574_IO((Byte & 0xF0) | 0x0D); //Send tbe MSB with the Blackligh ON, Enable ON, RS ON and RW OFF
            PCF8574_IO((Byte & 0xF0) | 0x09); //Same but with Enable OFF
            PCF8574_IO((Byte & 0x0F) << 4 | 0x0D); //Send tbe MSB with the Blackligh ON, Enable ON, RS ON and RW OFF
            PCF8574_IO((Byte & 0x0F) << 4 | 0x09); //Same but with Enable OFF
            break;
        
        default:
            break;
    }
}

void LCD16X2_I2C_Init(void){ //Configure display LCD
    //4 Bits mode LCD Init Commands
    PCF8574_IO(0x00); //All PCF pins OFF
    __delay_ms(150); //LCD power on delay
    LCD16X2_I2C_Cmd(0x03); //Reset
    __delay_ms(5); //Datasheet defined
    LCD16X2_I2C_Cmd(0x03); //Reset   
    __delay_ms(5); //Datasheet defined
    LCD16X2_I2C_Cmd(0x03); //Reset   
    __delay_ms(5); //Datasheet defined
    LCD16X2_I2C_Cmd(0x02); //4 bits mode
    __delay_ms(5); //Datasheet defined
    LCD16X2_I2C_Cmd(0x28); //4 bits mode, 5x7, 16X2
    __delay_us(40); //Datasheet defined
    LCD16X2_I2C_Cmd(0x08); //Turn display OFF
    __delay_us(40); //Datasheet defined
    LCD16X2_I2C_Cmd(0x01); //Clear display
    __delay_ms(1); //Defined by testing
    LCD16X2_I2C_Cmd(0x06); //Cursor increment
    __delay_us(40); //Datasheet defined
    LCD16X2_I2C_Cmd(0x0F); //Cursor visible and blinking
    __delay_us(40); //Datasheet defined
}

void LCD16X2_I2C_Cmd(char Command){ //Send a command to display
    LCD16X2_I2C_Send(Command, 0); //Load and send the command
    __delay_us(250); //Defined by testing
}

void LCD16X2_I2C_Chr_CP(char Char){ //Write char at cursor position    
    LCD16X2_I2C_Send(Char, 1); //Load and send the data
}

void LCD16X2_I2C_Chr(char Line, char Column, char Char){ //Set cursor and Write Char
    LCD16X2_I2C_SetCursor(Line, Column); //Set Cursor
    LCD16X2_I2C_Chr_CP(Char); //Write data
}

void LCD16X2_I2C_Str_CP(char *String){ //Write String at cursor position
    while(*String){ //Wait for string end
        LCD16X2_I2C_Chr_CP(*String);
        ++String; //Increase string pointer position
    }
}

void LCD16X2_I2C_Str(char Line, char Column, char *String){ //Write string in display    
    LCD16X2_I2C_SetCursor(Line, Column); //Set Cursor
    LCD16X2_I2C_Str_CP(String); //Write data
}

void LCD16X2_I2C_SetCursor(char Line, char Column){ //Move cursor to a specific position
    switch(Line){ //Select line
        case 1: { //Verify if location is in line 1
            Column = Column + 0X7F; //Prepare command
            LCD16X2_I2C_Cmd(Column); //Set cursor at requested column in line 1
            break; //Exit switch
        }
        case 2: { //Verify if location is in line 1
            Column = Column + 0XBF; //Prepare command
            LCD16X2_I2C_Cmd(Column); //Set cursor at requested column in line 2
            break; //Exit switch
        }
    }
}