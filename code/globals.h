#ifndef GLOBALS_H
#define GLOBALS_H

void Temp_Init(void);
float Temp_Read(void);
void Fan_Control(float temp);
void PWM_Fan_Init(void);

void Light_Init(void);
float Light_Read(void);
void Light_AutoControl(float level);
void PWM_Light_Init(void);

void Display_Init(void);

void LCD_Print(const rom char *str);
void LCD_Print_RAM(char *str);
void LCD_Write(unsigned char v, unsigned char d);
void LCD_Clear(void);
void LCD_SetCursor(unsigned char row, unsigned char col);
void LCD_WriteNumber(int num);
void Seg_Update(int v);

void Keypad_Init(void);
char Keypad_Get_Key(void);
char Keypad_Wait_Key(void);

void Security_Init(void);
void Security_Check(void);
void Alarm_On(void);
void Alarm_Off(void);

void Devices_Init(void);
void Device_On(unsigned char device);
void Device_Off(unsigned char device);
void Device_Toggle(unsigned char device);
void All_Devices_Off(void);

void Timer_Init(void);
void Timer_DelayMs(unsigned int ms);
unsigned char Timer_Check_Tick(void);

#define DEVICE_FAN      0
#define DEVICE_LIGHT    1
#define DEVICE_HEATER   2
#define DEVICE_DOOR     3

void Emergency_Init(void);
void Emergency_Stop(void);

#define FAN_PIN         PORTCbits.RC2
#define DOOR_PIN        PORTCbits.RC7
#define BUZZER_PIN      PORTCbits.RC3
#define ALARM_LED_PIN   PORTCbits.RC4
#define LIGHT_PIN       PORTCbits.RC1
#define HEATER_PIN      PORTCbits.RC6

#define TEMP_THRESHOLD  35.0
#define LIGHT_THRESHOLD 30.0
#define MAX_ATTEMPTS    3

#endif
