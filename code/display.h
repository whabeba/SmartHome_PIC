#ifndef DISPLAY_H
#define DISPLAY_H

void Display_Init(void);
void LCD_Print(const char *str);
void LCD_Write(unsigned char v, unsigned char d);
void LCD_Clear(void);
void LCD_SetCursor(unsigned char row, unsigned char col);
void LCD_WriteNumber(int num);
void Seg_Update(int v);

#endif
