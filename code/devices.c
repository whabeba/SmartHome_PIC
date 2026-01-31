#include <p18f6722.h>
#include "globals.h"

unsigned char device_status[4] = {0, 0, 0, 0};

void Devices_Init(void) {
    // RC1 = Light PWM (CCP2) - handled by PWM_Light_Init
    // RC2 = Fan PWM (CCP1) - handled by PWM_Fan_Init
    TRISCbits.TRISC3 = 0;   // Buzzer
    TRISCbits.TRISC4 = 0;   // Alarm LED
    TRISCbits.TRISC5 = 0;   // (available)
    TRISCbits.TRISC6 = 0;   // Heater
    TRISCbits.TRISC7 = 0;   // Door (moved from RC2)
    
    PORTC = 0x00;
}

void Device_On(unsigned char device) {
    switch(device) {
        case DEVICE_FAN:
            CCPR1L = 255;  // Fan 100% via PWM
            device_status[0] = 1;
            break;
        case DEVICE_LIGHT:
            CCPR2L = 255;  // Light 100% via PWM
            device_status[1] = 1;
            break;
        case DEVICE_HEATER:
            HEATER_PIN = 1;
            device_status[2] = 1;
            break;
        case DEVICE_DOOR:
            DOOR_PIN = 1;
            device_status[3] = 1;
            break;
    }
}

void Device_Off(unsigned char device) {
    switch(device) {
        case DEVICE_FAN:
            CCPR1L = 0;  // Fan OFF via PWM
            device_status[0] = 0;
            break;
        case DEVICE_LIGHT:
            CCPR2L = 0;  // Light OFF via PWM
            device_status[1] = 0;
            break;
        case DEVICE_HEATER:
            HEATER_PIN = 0;
            device_status[2] = 0;
            break;
        case DEVICE_DOOR:
            DOOR_PIN = 0;
            device_status[3] = 0;
            break;
    }
}

void Device_Toggle(unsigned char device) {
    if(device < 4) {
        if(device_status[device]) {
            Device_Off(device);
        } else {
            Device_On(device);
        }
    }
}

void All_Devices_Off(void) {
    CCPR1L = 0;       // Fan PWM OFF
    CCPR2L = 0;       // Light PWM OFF
    HEATER_PIN = 0;
    DOOR_PIN = 0;
    BUZZER_PIN = 0;
    ALARM_LED_PIN = 0;
    device_status[0] = 0;
    device_status[1] = 0;
    device_status[2] = 0;
    device_status[3] = 0;
}

