#define FCY 16000000UL
#include <libpic30.h>
#include <string.h>
#include <stdio.h>
#include "xc.h"
#include "init.h"
#include "lcd_funcs.h"
#include "buffer_funcs.h"

volatile int buffer[BUFFER_SIZE] = {0};
volatile int buffer_index = 0;
volatile long int avg = 0;

//T2 interrupt (logic for sending out refreshes to LCD)
void __attribute__((interrupt, auto_psv)) _T2Interrupt(void)
{
    _T2IF = 0;
    
    //fetch average
    avg = getAvg();
    
    //logic for formatting our output as a string
	char adStr[9];
    sprintf(adStr, "%6.4f V", (3.3 / 1024) * avg);  //x.xxxx V
    
    //send string to LCD
    lcd_printStr(adStr);
}

//happens once TMR3 hits PR3
void __attribute__((interrupt, auto_psv)) _ADC1Interrupt(void)
{
    static int digitalValue = 0;
    
    _AD1IF = 0;                     //clear ADC flag
    digitalValue = ADC1BUF0;        //read AN0 digitalValue
    putVal(digitalValue);           //send out to buffer
}

//put value inside buffer
void putVal(int newValue)
{
    //puts newValue inside buffer
    buffer[buffer_index] = newValue;
    
    //tracks how many elements were put in the buffer
    buffer_index++;
    
    //ensures we don't go over BUFFER_SIZE
    buffer_index = buffer_index % BUFFER_SIZE;
}

//calculate average size inside buffer
long int getAvg(void)
{
    //reset avg
    long int getAvg = 0;
    
    //calculates average by going through buffer
    for(int i = 0; i < BUFFER_SIZE; i++)
    {
        getAvg = getAvg + buffer[i];
    }
    
    getAvg = (getAvg / BUFFER_SIZE);
    
    //returns average
    return getAvg;
}