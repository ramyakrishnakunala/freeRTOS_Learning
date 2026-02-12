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
        printf("Task1 running\n");
        fflush(stdout);

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

int main()
{
    printf("hi\n");

if(xTaskCreate(Task1, "Task1", 4096, NULL, 1, NULL) != pdPASS)
{
    printf("Task create failed\n");
}


    vTaskStartScheduler();

  
return 0;
}
