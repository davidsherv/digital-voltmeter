#ifndef BUFFER_FUNCS_H
#define	BUFFER_FUNCS_H

#define BUFFER_SIZE 128

extern volatile int buffer[BUFFER_SIZE];
extern volatile int buffer_index;
extern volatile long int avg;

void __attribute__((interrupt, auto_psv)) _T2Interrupt(void);
void __attribute__((interrupt, auto_psv)) _ADC1Interrupt(void);
void putVal(int newValue);
long int getAvg(void);

#endif
