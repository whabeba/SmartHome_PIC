#include <p18f6722.h>
#include <string.h>
#include "globals.h"

static int attempt_count = 0;
static unsigned char system_locked = 0;

void Security_Init(void) {
    TRISCbits.TRISC3 = 0;
    TRISCbits.TRISC4 = 0;
    BUZZER_PIN = 0;
    ALARM_LED_PIN = 0;
    attempt_count = 0;
    system_locked = 0;
}

void Alarm_On(void) {
    BUZZER_PIN = 1;
    ALARM_LED_PIN = 1;
}

void Alarm_Off(void) {
    BUZZER_PIN = 0;
    ALARM_LED_PIN = 0;
}

void Security_Check(void) {
    static const rom char password[5] = "1234";
    char input[5];
    int count;
    char key;
    unsigned char authenticated = 0;

    while (!authenticated) {
        if (system_locked) {
            LCD_Clear();
            LCD_Print("SYSTEM LOCKED!");
            LCD_SetCursor(1, 0);
            LCD_Print("Wait 30 sec...");
            Timer_DelayMs(30000);
            system_locked = 0;
            attempt_count = 0;
            Alarm_Off();
        }

        LCD_Clear();
        LCD_Print("Enter Password:");
        LCD_SetCursor(1, 0);
        
        count = 0;
        while (count < 4) {
            key = Keypad_Get_Key();
            if (key != 0 && key >= '0' && key <= '9') {
                input[count] = key;
                LCD_Print("*");
                count++;
                while (Keypad_Get_Key() != 0); // Wait for release
                Timer_DelayMs(100);
            }
        }


        
        input[4] = '\0'; // Null terminate string

        // Manual comparison to avoid ROM/RAM pointer issues with strcmp
        authenticated = 1;
        for(count = 0; count < 4; count++) {
             if(input[count] != password[count]) {
                 authenticated = 0;
                 break;
             }
        }

        if (authenticated) {
            
            attempt_count = 0;
            LCD_Clear();
            LCD_Print("Access Granted");
            LCD_SetCursor(1, 0);
            LCD_Print("Welcome Home!");
            Device_On(DEVICE_DOOR);
            Timer_DelayMs(3000);
            Timer_DelayMs(3000);
            // authenticated is already 1
        } else {
            // Debug: Show what was received
            LCD_Clear();
            LCD_Print("RX: ");
            input[4] = 0; // Null terminate
            LCD_Print_RAM(input);
            Timer_DelayMs(2000);

            attempt_count++;
            LCD_Clear();
            LCD_Print("Access Denied!");

            if (attempt_count >= MAX_ATTEMPTS) {
                LCD_SetCursor(1, 0);
                LCD_Print("ALARM ACTIVE!");
                Alarm_On();
                system_locked = 1;
                Timer_DelayMs(2000);
            } else {
                LCD_SetCursor(1, 0);
                LCD_Print("Attempts: ");
                LCD_WriteNumber(MAX_ATTEMPTS - attempt_count);
                Timer_DelayMs(2000);
            }
            // Loop will restart automatically
        }
    }
}