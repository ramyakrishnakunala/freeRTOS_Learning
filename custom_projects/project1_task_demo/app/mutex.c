#include<stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

SemaphoreHandle_t xI2CMutex;

void vApplicationMallocFailedHook()
{
printf("malloc failed\n");
}

void I2C_Access(char *TaskName)
{
printf("%s: Using I2C ....\n",TaskName);
vTaskDelay(pdMS_TO_TICKS(1000));
printf("%s: Done with I2C ....\n",TaskName);
}

void TempTask()
{

while(1)

{
	if(xSemaphoreTake(xI2CMutex,portMAX_DELAY)==pdTRUE)
	{
	I2C_Access("Temp Task");
	xSemaphoreGive(xI2CMutex);
	}
	vTaskDelay(pdMS_TO_TICKS(100));
}
}

void EEPROMTask()
{
while(1)
{
	if(xSemaphoreTake(xI2CMutex,portMAX_DELAY)==pdTRUE)
	{
	I2C_Access("EEPROMTask");
	xSemaphoreGive(xI2CMutex);
	}
vTaskDelay(pdMS_TO_TICKS(100));
}
}

void main()
{
xI2CMutex=xSemaphoreCreateMutex();

if(xI2CMutex==NULL)
{
printf("semaphore creation failed\n");
}

xTaskCreate(TempTask,"TempTask",128,NULL,1,NULL);
xTaskCreate(EEPROMTask,"EEPROM Task",128,NULL,2,NULL);

vTaskStartScheduler();

}


