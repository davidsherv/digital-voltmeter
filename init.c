#define FCY 16000000UL
#include <libpic30.h>
#include <string.h>
#include <stdio.h>
#include "xc.h"
#include "init.h"
#include "lcd_funcs.h"
#include "buffer_funcs.h"

void pic24_init(void)
{
    CLKDIVbits.RCDIV = 0;          //16 Mhz
    AD1PCFG = 0xfffe;              //all digital except, RA0 analog
    TRISB = 0;                     //default LATB to output
    TRISA = 0;                     //default LATA to output
    TRISAbits.TRISA0 = 1;          //set LATA1 input (RA0)
}

void tmr_init(void)
{    
    //setup timer 2 register (100ms)
    T2CON = 0;
    T2CONbits.TCKPS = 0b10;                     //enables 1:64 pre-scalar
    TMR2 = 0;                                   //reset TMR2 counter
    PR2 = 24999;                                //25,000 total cycles
    _T2IE = 1;                                  //enables interrupt
    T2CONbits.TON = 1;                          //turn on timer
    
    //setup timer 3 register (62.5ms in case of K = 16 or 7.8125ms in case of K = 128)
    T3CON = 0;
    T3CONbits.TCKPS = 0b10;                     //enables 1:64 pre-scalar
    TMR3 = 0;                                   //reset TMR3 counter
    PR3 = K128;                                  //sample rate (defined above)
    T3CONbits.TON = 1;                          //turn on timer
}

void adc_init(void)
{
   //reset ADC
    AD1CON1 = 0;
    AD1CON2 = 0;
    AD1CON3 = 0;
    AD1CHS = 0;
    
    //setup ADC
    AD1CON1bits.ASAM = 1;                       //auto-sampling
    AD1CON1bits.SSRC = 0b010;                   //auto-conversion
    AD1CON3bits.SAMC = 1;                       //Tad = Tad * 1
    AD1CON3bits.ADCS = 1;                       //Tad = 2 * Tcy (minimum 75 ns)
    _AD1IF = 0;                                 //clear ADC flag
    _AD1IE = 1;                                 //enable ADC interrupt
     AD1CON1bits.ADON = 1;                      //enable ADC
}

void lcd_init(void)
{
    _I2CEN = 0;
    I2C1BRG = 0x9D;
    _MI2C1IF = 0;
    _I2CEN = 1;
    
    //reset LCD
    __delay_ms(100);
    LATBbits.LATB6 = 0;
    __delay_ms(100);
    LATBbits.LATB6 = 1;
    __delay_ms(100);
    
    lcd_cmd(0x01);              //clear LCD display
    
    //RE = 1
    lcd_cmd(0x3A);              //function set, RE = 1
    lcd_cmd(0x06);              //entry mode set
    lcd_cmd(0x1E);              //bias setting
    
    //RE = 0, IS = 1
    lcd_cmd(0x39);              //function set, RE = 0, IS = 1
    lcd_cmd(0x1B);              //internal OSC frequency
    lcd_cmd(0x6E);              //follower control
    lcd_cmd(0x56);              //power control
    lcd_cmd(0x7A);              //contrast set
    
    //RE = 0, IS = 0
    lcd_cmd(0x38);              //function set, RE = 0, IS = 0
    lcd_cmd(0x0C);              //display on, cursor and blink off
    
    //RE = 1 (sets double line config mode)
    lcd_cmd(0x3A);              //function set, RE = 1
    lcd_cmd(0x09);              //extended function set (assumes RE = 1)
    lcd_cmd(0x1A);              //double-height/bias/dot-shift (assumes RE = 1)
    lcd_cmd(0x3C);              //function set, RE = 0, IS = 0  
}

void buffer_init(void)
{
    //resets buffer
    for(int i = 0; i < BUFFER_SIZE; i++)
    {
        buffer[i] = 0;
    }
    
    //reset buffer_index
    buffer_index = 0;
}