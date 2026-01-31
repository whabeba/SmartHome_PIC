#include <p18f6722.h>
#include "globals.h"

// ==========================================
// Keypad Initialization
// ==========================================
void Keypad_Init(void) {
    // Hardware Setup:
    // RB0 = Emergency Interrupt (Input)
    // RB1-RB3 = Rows 1-3 (Outputs, Active Low Scan)
    // RD0     = Row 4 (Output, Active Low Scan)
    // RB4-RB7 = Columns 1-4 (Inputs with Pull-ups)
    
    TRISBbits.TRISB0 = 1;  // Input for Emergency Button
    
    // Configure Row Pins as Outputs
    TRISBbits.TRISB1 = 0;
    TRISBbits.TRISB2 = 0;
    TRISBbits.TRISB3 = 0;
    
    TRISDbits.TRISD0 = 0;  // Output for Row 4
    LATDbits.LATD0 = 1;    // Set Default High (Idle)
    
    // Configure Column Pins as Inputs
    TRISBbits.TRISB4 = 1;
    TRISBbits.TRISB5 = 1;
    TRISBbits.TRISB6 = 1;
    TRISBbits.TRISB7 = 1;
    
    // Enable Internal Pull-up Resistors on PORTB
    // This allows column pins to read HIGH when not pressed, and LOW when pressed (if row is LOW)
    INTCON2bits.RBPU = 0; // 0 = Enable Pull-ups
}

// ==========================================
// Scan Keypad (Non-Blocking)
// ==========================================
char Keypad_Get_Key(void) {
    int r, i;
    // Map of Keypad Layout
    char keys[4][4] = {
        {'7', '8', '9', 'C'}, // Row 1 (RB1)
        {'4', '5', '6', 'B'}, // Row 2 (RB2)
        {'1', '2', '3', 'A'}, // Row 3 (RB3)
        {'*', '0', '#', 'D'}  // Row 4 (RD0)
    };
    
    // ------------------------------------
    // Scan Rows 1-3 (connected to RB1-RB3)
    // ------------------------------------
    for(r = 0; r < 3; r++) {
        // Drive current row LOW (active)
        // Others High
        // (Shift 1 to position r+1 for RB1, RB2, RB3)
        LATB = (LATB & 0xF1) | (~(1 << (r + 1)) & 0x0E);
        
        // Short delay for signal stabilization
        for(i = 0; i < 100; i++);
        
        // Check Columns (Active Low due to grounded row)
        if(!PORTBbits.RB4) return keys[r][0]; // Col 1
        if(!PORTBbits.RB5) return keys[r][1]; // Col 2
        if(!PORTBbits.RB6) return keys[r][2]; // Col 3
        if(!PORTBbits.RB7) return keys[r][3]; // Col 4
    }
    
    // Reset Rows 1-3 to HIGH (Inactive)
    LATBbits.LATB1 = 1;
    LATBbits.LATB2 = 1;
    LATBbits.LATB3 = 1;
    
    // ------------------------------------
    // Scan Row 4 (connected to RD0)
    // ------------------------------------
    LATDbits.LATD0 = 0;          // Drive Row 4 Low
    for(i = 0; i < 100; i++);    // Delay
    
    // Check Columns
    if(!PORTBbits.RB4) { LATDbits.LATD0 = 1; return keys[3][0]; }
    if(!PORTBbits.RB5) { LATDbits.LATD0 = 1; return keys[3][1]; }
    if(!PORTBbits.RB6) { LATDbits.LATD0 = 1; return keys[3][2]; }
    if(!PORTBbits.RB7) { LATDbits.LATD0 = 1; return keys[3][3]; }
    
    LATDbits.LATD0 = 1;          // Restore Row 4 High
    
    return 0; // No key pressed
}

// ==========================================
// Wait for Key Press (Blocking)
// ==========================================
char Keypad_Wait_Key(void) {
    char key;
    // Wait until scanning returns a valid key
    while((key = Keypad_Get_Key()) == 0);
    
    // Wait until key is released (Debouncing/No auto-repeat)
    while(Keypad_Get_Key() != 0);
    
    return key;
}