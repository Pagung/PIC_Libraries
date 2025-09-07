/* 
 * File:   LCD16X2.h
 * Author: pagun
 *
 * Created on 17 de Setembro de 2023, 15:53
 */

#ifndef LCD16X2_H
#define	LCD16X2_H

//LCD commands
#define LCD_Clear 0x01
#define LCD_Shift_Left 0x18
#define LCD_Shift_Right 0x1C
#define LCD_Cursor_Off 0x0C
#define LCD_Cursor_Blink 0x0D
#define LCD_Cursor_Alt 0x0F
#define LCD_Cursor_Home 0x02

void LCD16X2_Init(void); //Configure display LCD
void LCD16X2_Chr(char Line, char Column, char Char); //Set cursor and Write Char
void LCD16X2_Chr_CP(char Char); //Write Char at cursor position
void LCD16X2_Str(char Line, char Column, char *String); //Set cursor and Write String
void LCD16X2_Str_CP(char *String); //Write String at cursor position
void LCD16X2_Cmd(char Command); //Write Command
void LCD16X2_Clk(void); //Write a Clock at Enable pin
void LCD16X2_SetCursor(char Line, char Column); //Set cursor at desired position

#endif	/* LCD16X2_H */