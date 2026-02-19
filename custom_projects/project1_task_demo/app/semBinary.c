#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>
#include "semphr.h"

SemaphoreHandle_t xUARTSemaphore;

void vApplicationMallocFailedHook()
{
	printf("malloc failed\n");
}

void TaskA(void *pvParameters)
{
    while(1)
    {
      if(xSemaphoreTake(xUARTSemaphore,portMAX_DELAY) == pdTRUE)
	{     

        printf("Task A: Line 1\n");
        vTaskDelay(pdMS_TO_TICKS(10));
        printf("Task A: Line 2\n");
        vTaskDelay(pdMS_TO_TICKS(10));
        printf("Task A: Line 3\n\n");

	xSemaphoreGive(xUARTSemaphore);
	}
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void TaskB(void *pvParameters)
{
    while(1)
    {
      if(xSemaphoreTake(xUARTSemaphore,portMAX_DELAY) == pdTRUE)
        {
        printf("Task B: Line 1\n");
        vTaskDelay(pdMS_TO_TICKS(10));
        printf("Task B: Line 2\n");
        vTaskDelay(pdMS_TO_TICKS(10));
        printf("Task B: Line 3\n\n");

	xSemaphoreGive(xUARTSemaphore);
	}
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

int main(void)
{
    xUARTSemaphore =xSemaphoreCreateBinary();

   if(xUARTSemaphore !=NULL)
    {
    xSemaphoreGive(xUARTSemaphore);
    xTaskCreate(TaskA, "TaskA", 1024, NULL, 1, NULL);
    xTaskCreate(TaskB, "TaskB", 1024, NULL, 1, NULL);

    vTaskStartScheduler();
    }
    while(1);
}
