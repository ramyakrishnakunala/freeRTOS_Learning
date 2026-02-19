#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <stdio.h>

QueueHandle_t xQueue;

void vApplicationMallocFailedHook(void)
{
    printf("Malloc failed!\n");
    while(1);
}

void ProducerTask(void *pvParameters)
{
    int value = 0;

    while(1)
    {
        value++;

        // Try sending without blocking (block time = 0)
        if (xQueueSend(xQueue, &value, portMAX_DELAY) == pdPASS)
        {
            printf("Produced: %d\n", value);
        }
        else
        {
            printf("Queue FULL! Could not send: %d\n", value);
        }

       // vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void ConsumerTask(void *pvParameters)
{
    int received;

    while(1)
    {
        if (xQueueReceive(xQueue, &received, portMAX_DELAY) == pdPASS)
        {
            printf("Consumed: %d\n", received);
        }

        //vTaskDelay(pdMS_TO_TICKS(1000));  // Slow consumer
    }
}

void wishTask()
{
   while(1)
	{
	  TickType_t now = xTaskGetTickCount();
	  printf("Hello!, Delta = %lu\n", now);
	  vTaskDelay(pdMS_TO_TICKS(200));	
}
}
	 


int main(void)
{
    xQueue = xQueueCreate(3, sizeof(int));  // length=3

    if (xQueue == NULL)
    {
        printf("Queue creation failed!\n");
        while(1);
    }

    xTaskCreate(ProducerTask, "Producer", 1024, NULL, 3, NULL);
    xTaskCreate(ConsumerTask, "Consumer", 1024, NULL, 2, NULL);
//    xTaskCreate(wishTask,"wish",1024,NULL,1,NULL);
    vTaskStartScheduler();

    while(1);
}
