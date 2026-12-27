#define FCY 16000000UL
#include <libpic30.h>
#include <string.h>
#include <stdio.h>
#include "xc.h"
#include "init.h"
#include "lcd_funcs.h"
#include "buffer_funcs.h"

//print a string to LCD logic
void lcd_printStr(char *str)
{
    //reset to column 0
    char y = 0;
    
    //reset cursor
    lcd_setCursor(0, 0);
    
    //print 8 chars of string + wait for null term
    for(int i = 0; i < 8; i++)
    {
        //set cursor and print out letter
        lcd_setCursor(0, y);
        lcd_printChar(str[i]);
        
        //move to next column
        y++;
    }
}

//cursor set logic
void lcd_setCursor(char x, char y)
{
    char row = x;
    char column = y;
    char cursorPosition = 0;
    
    //logic for row/column
    if(row == 0)
    {
        (cursorPosition = 0x00 + column);
    }
    else
    {
        (cursorPosition = 0x20 + column);
    }
    
    //bit mask for setting DDRAM
    cursorPosition = (cursorPosition | 0x80);
    lcd_cmd(cursorPosition);
}

//command logic
void lcd_cmd(char cmd)
{
    //begin start sequence
    I2C1CONbits.SEN = 1;                        //start sequence
    while (I2C1CONbits.SEN == 1);               //wait for start sequence to finish
    
    //address byte
    _MI2C1IF = 0;
    I2C1TRN = LCD_ADDRESS_WRITE;                //bits 0 is R/NW, bits 1-7 is address
    while(!_MI2C1IF);                           //wait for transmission interrupt flag
    
    //control byte
    _MI2C1IF = 0;
    I2C1TRN = 0b00000000;                       //bits 0-5 is control byte, bit 6 is data/control, bit 7 is continuation
    while(!_MI2C1IF);                           //wait for transmission interrupt flag
    
    //command/data byte
    _MI2C1IF = 0;
    I2C1TRN = cmd;                              //bits 0-7 is command/data byte
    while(!_MI2C1IF);                           //wait for transmission interrupt flag
    
    I2C1CONbits.PEN = 1;                        //stop sequence
    while(I2C1CONbits.PEN == 1);                //wait for stop sequence to finish
}

//data logic
void lcd_printChar(char printChar)
{
    //begin start sequence
    I2C1CONbits.SEN = 1;                        //start sequence
    while (I2C1CONbits.SEN == 1);               //wait for start sequence to finish
    
    //address byte
    _MI2C1IF = 0;
    I2C1TRN = LCD_ADDRESS_WRITE;                //bits 0 is R/NW, bits 1-7 is address
    while(!_MI2C1IF);                           //wait for transmission interrupt flag
    
    //control byte
    _MI2C1IF = 0;
    I2C1TRN = 0b01000000;                       //bits 0-5 is control byte, bit 6 is data/control, bit 7 is continuation
    while(!_MI2C1IF);                           //wait for transmission interrupt flag
    
    //command/data byte
    _MI2C1IF = 0;
    I2C1TRN = printChar;                        //bits 0-7 is command/data byte
    while(!_MI2C1IF);                           //wait for transmission interrupt flag
    
    I2C1CONbits.PEN = 1;                        //stop sequence
    while(I2C1CONbits.PEN == 1);                //wait for stop sequence to finish
}