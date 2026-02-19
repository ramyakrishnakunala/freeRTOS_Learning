#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"
#include <stdio.h>

SemaphoreHandle_t xCountingSem;
TimerHandle_t xTimer;

void vApplicationMallocFailedHook()
{
    printf("malloc failed\n");
}


/* Timer Callback (simulating interrupt event) */
void vTimerCallback(TimerHandle_t xTimer)
{
    /* Give semaphore (normal API because timer task context) */
    xSemaphoreGive(xCountingSem);

    printf("Timer fired -> Event generated\n");
}

/* Task waiting on semaphore */
void vEventTask(void *pvParameters)
{
    while(1)
    {
        /* Wait indefinitely for event */
        if(xSemaphoreTake(xCountingSem, portMAX_DELAY) == pdTRUE)
        {
            printf("Task processed one event\n");
        }
    }
}

int main(void)
{
    /* Create counting semaphore (max count 10, initial 0) */
    xCountingSem = xSemaphoreCreateCounting(10, 0);

    /* Create software timer (fires every 1 second) */
    xTimer = xTimerCreate("Timer",
                          pdMS_TO_TICKS(1000),
                          pdTRUE,
                          NULL,
                          vTimerCallback);

    /* Create task */
    xTaskCreate(vEventTask, "EventTask", 1024, NULL, 2, NULL);

    /* Start timer */
    xTimerStart(xTimer, 0);

    /* Start scheduler */
    vTaskStartScheduler();

    while(1);
}
