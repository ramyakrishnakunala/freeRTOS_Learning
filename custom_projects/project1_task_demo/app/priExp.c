
#include "FreeRTOS.h"
#include <stdio.h>
#include "task.h"


void vApplicationMallocFailedHook(void)
{
    printf("Malloc failed!\n");
    while(1);
}

void Task1()
{

while(1)
{
	uint32_t arr_task1[100];
UBaseType_t stackLeft;
stackLeft=uxTaskGetStackHighWaterMark(NULL);
printf("Task1 running , %ld\n",stackLeft);
//fflush(stdout);
}
}

void Task2()
{
while(1)
{
uint32_t arr_task2[50];
for(int i=0;i<50;i++)
{
arr_task2[i]=i;
}
UBaseType_t stackLeft;
stackLeft=uxTaskGetStackHighWaterMark(NULL);
printf("Task2 Running , %ld\n",stackLeft);
//vTaskDelay(pdMS_TO_TICKS(5000));
}
}


void main()
{
printf("hi\n");

if(xTaskCreate(Task1,"Task1",128,NULL,1,NULL)!=pdPASS)
{
printf("Task create failed\n");
}

if(xTaskCreate(Task2,"Task2",64,NULL,2,NULL)!=pdPASS)
{
printf("Task Create failed\n");
}

vTaskStartScheduler();

}

