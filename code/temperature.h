#ifndef TEMPERATURE_H
#define TEMPERATURE_H

void Temp_Init(void);
float Temp_Read(void);
void Fan_Control(float temp);

#endif
