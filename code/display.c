#include <p18f6722.h>
#include "globals.h"

#define RS LATDbits.LATD2
#define EN LATDbits.LATD3

static void LCD_Delay(unsigned int count) {
    unsigned int i;
    for(i = 0; i < count; i++);
}

static void LCD_Strobe(void) {
    EN = 1;
    LCD_Delay(200);
    EN = 0;
    LCD_Delay(200);
}

void LCD_Write(unsigned char v, unsigned char d) {
    RS = d;
    
    PORTD = (PORTD & 0x0F) | (v & 0xF0);
    LCD_Strobe();
    
    PORTD = (PORTD & 0x0F) | ((v << 4) & 0xF0);
    LCD_Strobe();
    
    if(d == 0) {
        if(v == 0x01 || v == 0x02) {
            LCD_Delay(5000);
        } else {
            LCD_Delay(1000);
        }
    } else {
        LCD_Delay(500);
    }
}

void LCD_Clear(void) {
    LCD_Write(0x01, 0);
}

void LCD_SetCursor(unsigned char row, unsigned char col) {
    unsigned char addr;
    if(row == 0) {
        addr = 0x80 + col;
    } else {
        addr = 0xC0 + col;
    }
    LCD_Write(addr, 0);
}

void LCD_WriteNumber(int num) {
    char buffer[6];
    int i = 0;
    int temp;
    
    if(num < 0) {
        LCD_Write('-', 1);
        num = -num;
    }
    
    if(num == 0) {
        LCD_Write('0', 1);
        return;
    }
    
    temp = num;
    while(temp > 0) {
        i++;
        temp = temp / 10;
    }
    
    buffer[i] = 0;
    while(num > 0) {
        i--;
        buffer[i] = '0' + (num % 10);
        num = num / 10;
    }

    LCD_Print_RAM(buffer);
}

void Display_Init(void) {
    TRISD = 0x00;
    TRISE = 0x00;
    TRISFbits.TRISF0 = 0;
    TRISFbits.TRISF1 = 0;
    
    PORTFbits.RF0 = 0;
    PORTFbits.RF1 = 0;
    
    LCD_Delay(50000);
    
    RS = 0;
    
    PORTD = (PORTD & 0x0F) | 0x30;
    LCD_Strobe();
    LCD_Delay(10000);
    
    PORTD = (PORTD & 0x0F) | 0x30;
    LCD_Strobe();
    LCD_Delay(1000);
    
    PORTD = (PORTD & 0x0F) | 0x30;
    LCD_Strobe();
    LCD_Delay(1000);
    
    PORTD = (PORTD & 0x0F) | 0x20;
    LCD_Strobe();
    LCD_Delay(1000);
    
    LCD_Write(0x28, 0);
    LCD_Write(0x0C, 0);
    LCD_Write(0x06, 0);
    LCD_Write(0x01, 0);
}

void Seg_Update(int v) {
    unsigned char code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66,
                            0x6D, 0x7D, 0x07, 0x7F, 0x6F};
    
    PORTFbits.RF0 = 0;
    PORTFbits.RF1 = 0;
    
    if(v >= 0 && v <= 9) {
        PORTE = code[v];
    }
}

void LCD_Print(const rom char *str) {
    while(*str) {
        LCD_Write(*str++, 1);
    }
}

void LCD_Print_RAM(char *str) {
    while(*str) {
        LCD_Write(*str++, 1);
    }
}
