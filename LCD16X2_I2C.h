/* 
 * File:   LCD16X2_I2C.h
 * Author: pagun
 *
 * Created on 2 de Março de 2024, 11:50
 */

#ifndef LCD16X2_I2C_H
#define	LCD16X2_I2C_H

//PCF Address + Write command
#define PCF_Addr_W 0x4E //0x20 << 1 = 0x40 with an ZERO on the LSB

//LCD commands
#define LCD_Clear 0x01
#define LCD_Shift_Left 0x18
#define LCD_Shift_Right 0x1C
#define LCD_Cursor_Off 0x0C
#define LCD_Cursor_Blink 0x0D
#define LCD_Cursor_Alt 0x0F
#define LCD_Cursor_Home 0x02

void LCD16X2_I2C_Send(unsigned char Byte, unsigned char RS); //Load data to PCF output port
void LCD16X2_I2C_Init(void); //Configure display LCD
void LCD16X2_I2C_Chr(char Line, char Column, char Char); //Set cursor and Write Char
void LCD16X2_I2C_Chr_CP(char Char); //Write Char at cursor position
void LCD16X2_I2C_Str(char Line, char Column, char *String); //Set cursor and Write String
void LCD16X2_I2C_Str_CP(char *String); //Write String at cursor position
void LCD16X2_I2C_Cmd(char Command); //Write Command
void LCD16X2_I2C_SetCursor(char Line, char Column); //Set cursor at desired position

#endif	/* LCD16X2_I2C_H */