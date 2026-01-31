#include <p18f6722.h>
#include "globals.h"

// Tick counter for periodic tasks
static volatile unsigned char timer_tick = 0;
static volatile unsigned int tick_counter = 0;

void Timer_Update(void) {
    // Timer0 interrupt
    if (INTCONbits.TMR0IF) { 
        INTCONbits.TMR0IF = 0; 
        
        TMR0H = 0x0B;
        TMR0L = 0xDC;

        tick_counter++;
        if(tick_counter >= 10) {  // ~100ms tick
            timer_tick = 1;
            tick_counter = 0;
        }
    }
}

void Timer_Init(void) {
    T0CON = 0x07; 
    TMR0H = 0x0B;
    TMR0L = 0xDC;

    INTCONbits.TMR0IF = 0; 
    INTCONbits.TMR0IE = 1; 
    INTCONbits.GIE = 1;    
    INTCONbits.PEIE = 1;    
    
    T0CONbits.TMR0ON = 1;   
}

void Timer_DelayMs(unsigned int ms) {
    unsigned int i;
    volatile unsigned int j;
    for (i = 0; i < ms; i++) {
        for (j = 0; j < 330; j++); 
    }
}

unsigned char Timer_Check_Tick(void) {
    if(timer_tick) {
        timer_tick = 0;
        return 1;
    }
    return 0;
}