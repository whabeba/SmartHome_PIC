#include <p18f6722.h>
#include "globals.h"

void Light_Init(void) {
    TRISAbits.TRISA1 = 1;
}

float Light_Read(void) {
    int res;
    
    ADCON0bits.CHS0 = 1;
    ADCON0bits.CHS1 = 0;
    ADCON0bits.CHS2 = 0;
    ADCON0bits.CHS3 = 0;
    
    ADCON0bits.GO = 1;
    while(ADCON0bits.GO);
    
    res = (ADRESH << 8) | ADRESL;
    return (res / 10.23);
}

void PWM_Light_Init(void) {
    TRISCbits.TRISC1 = 0;      // RC1 as output (CCP2)
    CCP2CON = 0x0C;            // PWM mode
    CCPR2L = 0;                // Start with 0% duty
    // Note: PR2 and T2CON already set by PWM_Fan_Init
}

void Light_AutoControl(float level) {
    unsigned char duty;
    
    if(level >= LIGHT_THRESHOLD) {
        duty = 0;  // Light OFF (bright environment)
    } else if(level <= 5.0) {
        duty = 255;  // Light 100% (very dark)
    } else {
        // Inverse proportional: darker = brighter light
        duty = (unsigned char)((LIGHT_THRESHOLD - level) * (255.0 / LIGHT_THRESHOLD));
    }
    
    CCPR2L = duty;
}