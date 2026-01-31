#ifndef DEVICES_H
#define DEVICES_H

#define DEVICE_FAN      0
#define DEVICE_LIGHT    1
#define DEVICE_HEATER   2
#define DEVICE_DOOR     3

void Devices_Init(void);
void Device_On(unsigned char device);
void Device_Off(unsigned char device);
void Device_Toggle(unsigned char device);
void All_Devices_Off(void);

#endif
