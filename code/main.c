#include <p18f6722.h>
#include "globals.h"

void High_ISR(void); // Function Prototype

#pragma config OSC = HS
#pragma config FCMEN = OFF
#pragma config IESO = OFF
#pragma config PWRT = ON
#pragma config BOREN = OFF
#pragma config WDT = OFF
#pragma config MCLRE = ON
#pragma config LVP = OFF

static unsigned char current_display = 0;

void Show_Temperature(float temp) {
    LCD_SetCursor(0, 0);
    LCD_Print("Temp: ");
    LCD_WriteNumber((int)temp);
    LCD_Print(" C    ");
}

void Show_Light(float light) {
    LCD_SetCursor(1, 0);
    LCD_Print("Light: ");
    LCD_WriteNumber((int)light);
    LCD_Print("%   ");
}

void Show_Status(void) {
    LCD_Clear();
    LCD_Print("Fan:");
    LCD_Print(CCPR1L > 0 ? "ON " : "OFF");
    LCD_Print(" Lt:");
    LCD_Print(CCPR2L > 0 ? "ON" : "OF");
    LCD_SetCursor(1, 0);
    LCD_Print("Door:");
    LCD_Print(DOOR_PIN ? "OPEN" : "SHUT");
}

void Process_Menu(char key) {
    switch(key) {
        case '1':
            current_display = 1;
            break;
        case '2':
            current_display = 2;
            break;
        case '3':
            current_display = 3;
            break;
        case 'A':
            Device_Toggle(DEVICE_FAN);
            break;
        case 'B':
            Device_Toggle(DEVICE_LIGHT);
            break;
        case 'C':
            Device_Toggle(DEVICE_HEATER);
            break;
        case 'D':
            Show_Status();
            Timer_DelayMs(2000);
            break;
        case '*':
            Emergency_Stop();
            break;
    }
}

void Emergency_Init(void) {
    TRISBbits.TRISB0 = 1;       // RB0 as input
    INTCON2bits.INTEDG0 = 0;    // Falling edge trigger
    INTCONbits.INT0IF = 0;      // Clear flag
    INTCONbits.INT0IE = 1;      // Enable INT0 interrupt
    INTCONbits.GIE = 1;         // Enable Global Interrupts
}

#pragma code high_vector=0x08
void interrupt_at_high_vector(void) {
    _asm GOTO High_ISR _endasm
}
#pragma code

#pragma interrupt High_ISR
void High_ISR(void) {
    if (INTCONbits.INT0IF) {
        INTCONbits.INT0IF = 0; // Clear flag
        Emergency_Stop();      // Execute Stop
    }
    Timer_Update(); // Check and handle Timer0
}

void Emergency_Stop(void) {
    All_Devices_Off();
    Alarm_Off();
    LCD_Clear();
    LCD_Print("EMERGENCY STOP!");
    LCD_SetCursor(1, 0);
    LCD_Print("All OFF");
    Timer_DelayMs(3000);
}

void main(void) {
    float temp, light;
    char key;
    
    Display_Init();
    Keypad_Init();
    Temp_Init();
    PWM_Fan_Init();             // Initialize PWM for fan
    Light_Init();
    PWM_Light_Init();           // Initialize PWM for light
    Devices_Init();
    Security_Init();
    Timer_Init();
    Emergency_Init();
    
    Security_Check();
    
    LCD_Clear();
    LCD_Print("System Ready");
    Timer_DelayMs(1000);
    current_display = 1;
    
    while(1) {
        temp = Temp_Read();
        light = Light_Read();
        
        Fan_Control(temp);
        Light_AutoControl(light);
        
        switch(current_display) {
            case 1:
                Show_Temperature(temp);
                Show_Light(light);
                break;
            case 2:
                Seg_Update((int)temp % 100 / 10);
                break;
            case 3:
                Seg_Update((int)light / 10);
                break;
        }
        
        key = Keypad_Get_Key();
        if(key != 0) {
            Process_Menu(key);
            while(Keypad_Get_Key() != 0);
        }
        
        Timer_DelayMs(200);
    }
}
