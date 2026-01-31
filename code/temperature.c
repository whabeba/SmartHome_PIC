#include <p18f6722.h>
#include "globals.h"

void Temp_Init(void) {
    TRISAbits.TRISA0 = 1;
    ADCON1 = 0x0D;
    ADCON2 = 0x92;
    ADCON0 = 0x01;
}

float Temp_Read(void) {
    int res;
    
    ADCON0bits.CHS0 = 0;
    ADCON0bits.CHS1 = 0;
    ADCON0bits.CHS2 = 0;
    ADCON0bits.CHS3 = 0;
    
    ADCON0bits.GO = 1;
    while(ADCON0bits.GO);
    
    res = (ADRESH << 8) | ADRESL;
    return (res * 0.48828);
}

void PWM_Fan_Init(void) {
    TRISCbits.TRISC2 = 0;      // RC2 as output (CCP1)
    PR2 = 249;                  // PWM Period for ~1kHz
    CCP1CON = 0x0C;            // PWM mode
    T2CON = 0x07;              // Timer2 ON, prescaler 16
    CCPR1L = 0;                // Start with 0% duty
}

void Fan_Control(float temp) {
    unsigned char duty;
    
    if(temp <= TEMP_THRESHOLD) {
        duty = 0;  // Fan OFF
    } else if(temp >= (TEMP_THRESHOLD + 10.0)) {
        duty = 255;  // Fan 100%
    } else {
        // Proportional: 0-100% based on temp above threshold
        duty = (unsigned char)((temp - TEMP_THRESHOLD) * 25.5);
    }
    
    CCPR1L = duty;
}