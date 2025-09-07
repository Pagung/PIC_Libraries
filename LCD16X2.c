#include "config.h"
#include "LCD16X2.h"

//Configure pins
#define LCD_Data_TRIS TRISD //LCD Data BUS TRIS
#define LCD_Data_PORT PORTD //LCD Data BUS PORT

#define LCD_RS_TRIS TRISAbits.TRISA2 //RS pin TRIS address
#define LCD_RS_PORT PORTAbits.RA2 //RS pin PORT address
#define LCD_RW_TRIS TRISAbits.TRISA3 //RW pin TRIS address
#define LCD_RW_PORT PORTAbits.RA3 //RW pin PORT address
#define LCD_EN_TRIS TRISAbits.TRISA5 //EN pin TRIS address
#define LCD_EN_PORT PORTAbits.RA5 //EN pin PORT address

void LCD16X2_Init(void){ //Configure display LCD
    //LCD Pins Config
    LCD_Data_TRIS = 0x00; //Set LCD Data Bus as OUTPUT
    LCD_Data_PORT = 0x00; //Set LCD Data Bus as LOW
    LCD_RS_TRIS = 0; //Set Data/Command pin as OUTPUT
    LCD_RS_PORT = 0; //Set Data/Command pin as LOW
    LCD_RW_TRIS = 0; //Set Read/Write pin as OUTPUT
    LCD_RW_PORT = 0; //Set Read/Write pin as LOW
    LCD_EN_TRIS = 0; //Set Enable pin as OUTPUT
    LCD_EN_PORT = 0; //Set Enable pin as LOW
    
    //8 Bits mode LCD Init Commands    
    __delay_ms(15); //LCD power on delay
    LCD16X2_Cmd(0x38); //Reset
    __delay_ms(5); //Datasheet defined
    LCD16X2_Cmd(0x38); //Reset   
    __delay_ms(5); //Datasheet defined
    LCD16X2_Cmd(0x38); //Reset   
    __delay_ms(5); //Datasheet defined
    LCD16X2_Cmd(0x38); //8 bits mode, 5x7, 16X2
    __delay_us(40); //Datasheet defined
    LCD16X2_Cmd(0x08); //Turn display OFF
    __delay_us(40); //Datasheet defined
    LCD16X2_Cmd(0x01); //Clear display
    __delay_ms(1); //Defined by testing
    LCD16X2_Cmd(0x06); //Cursor increment
    __delay_us(40); //Datasheet defined
    LCD16X2_Cmd(0x0C); //Cursor visible and blinking
    __delay_us(40); //Datasheet defined
}

void LCD16X2_Clk(void){ //Write a Clock at Enable pin
    LCD_EN_PORT = 1; //Set Enable pin HIGH
    __delay_us(150); //Defined by testing
    LCD_EN_PORT = 0; //Set Enable pin LOW
    __delay_us(150); //Defined by testing
}

void LCD16X2_Cmd(char Command){ //Send a command to display
    LCD_RS_PORT = 0; //Send data as a command
    LCD_Data_PORT = Command; //Load Command to PORTD 
    LCD16X2_Clk(); //Enable pin clock
    __delay_us(500); //Defined by testing
}

void LCD16X2_Chr_CP(char Char){ //Write char at cursor position    
    LCD_RS_PORT = 1; //Send data as a char
    LCD_Data_PORT = Char; //Load data to PORTD
    LCD16X2_Clk(); //Enable pin clock
}

void LCD16X2_Chr(char Line, char Column, char Char){ //Set cursor and Write Char
    LCD16X2_SetCursor(Line, Column); //Set Cursor
    LCD16X2_Chr_CP(Char); //Write data
}

void LCD16X2_Str_CP(char *String){ //Write String at cursor position
    while(*String){ //Wait for string end
        LCD_RS_PORT = 1; //Send data as a char
        LCD_Data_PORT = *String; //Load data to PORTD
        LCD16X2_Clk(); //Enable pin clock 
        ++String; //Increase string pointer position
    }
}

void LCD16X2_Str(char Line, char Column, char *String){ //Write string in display    
    LCD16X2_SetCursor(Line, Column); //Set Cursor
    LCD16X2_Str_CP(String); //Write data
}

void LCD16X2_SetCursor(char Line, char Column){ //Move cursor to a specific position
    switch(Line){ //Select line
        case 1: { //Verify if location is in line 1
            Column = Column + 0X7F; //Prepare command
            LCD16X2_Cmd(Column); //Set cursor at requested column in line 1
            break; //Exit switch
        }
        case 2: { //Verify if location is in line 1
            Column = Column + 0XBF; //Prepare command
            LCD16X2_Cmd(Column); //Set cursor at requested column in line 2
            break; //Exit switch
        }
    }
}