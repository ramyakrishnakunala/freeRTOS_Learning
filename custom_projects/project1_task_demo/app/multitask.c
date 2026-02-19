#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>


void vApplicationMallocFailedHook(void)
{
    printf("Malloc failed!\n");
    while(1);
}


void Task1(void *pvParameters)
{
    while(1)
    {
      UBaseType_t stackLeft;

      stackLeft = uxTaskGetStackHighWaterMark(NULL);
  
      printf("Task1 running, %d\n",stackLeft);
        fflush(stdout);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void Task2(void *pvParameters)
{
    while(1)
    {
	   UBaseType_t stackLeft;
        stackLeft = uxTaskGetStackHighWaterMark(NULL);
        printf("Task2 running, %d\n",stackLeft);
//        fflush(stdout);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

int main()
{
    printf("hi\n");

if(xTaskCreate(Task1, "Task1", 4096, NULL, 2, NULL) != pdPASS)
{
    printf("Task create failed\n");
}

if(xTaskCreate(Task2, "Task2", 4096, NULL, 2, NULL) != pdPASS)
{
    printf("Task create failed\n");
}

    vTaskStartScheduler();

  
return 0;
}
