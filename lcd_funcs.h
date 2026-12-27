#ifndef LCD_FUNCS_H
#define LCD_FUNCS_H

#define LCD_ADDRESS 0b0111100                                //address of lcd when SA0 is low
#define LCD_ADDRESS_WRITE ((LCD_ADDRESS << 1) & 0b11111110)  //address + bit 0 is R/nW
#define LCD_ADDRESS_READ ((LCD_ADDRESS << 1) | 0b00000001)   //address + bit 0 is R/nW

void lcd_printStr(char *str);
void lcd_setCursor(char x, char y);
void lcd_cmd(char cmd);
void lcd_printChar(char printChar);

#endif