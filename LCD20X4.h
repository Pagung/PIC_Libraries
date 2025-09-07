/* 
 * File:   LCD20X4.h
 * Author: pagun
 *
 * Created on 25 de Agosto de 2025, 18:25
 */

#ifndef LCD20X4_H
#define	LCD20X4_H

//LCD commands
#define LCD_Clear 0x01
#define LCD_Shift_Left 0x18
#define LCD_Shift_Right 0x1C
#define LCD_Cursor_Off 0x0C
#define LCD_Cursor_Blink 0x0D
#define LCD_Cursor_Alt 0x0F
#define LCD_Cursor_Home 0x02

void LCD20X4_Init(void); //Configure display LCD
void LCD20X4_Chr(char Line, char Column, char Char); //Set cursor and Write Char
void LCD20X4_Chr_CP(char Char); //Write Char at cursor position
void LCD20X4_Str(char Line, char Column, char *String); //Set cursor and Write String
void LCD20X4_Str_CP(char *String); //Write String at cursor position
void LCD20X4_Cmd(char Command); //Write Command
void LCD20X4_Clk(void); //Write a Clock at Enable pin
void LCD20X4_SetCursor(char Line, char Column); //Set cursor at desired position

#endif	/* LCD20X4_H */