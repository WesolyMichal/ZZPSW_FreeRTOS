#include "FreeRTOS.h"
#include "task.h"
#include "led.h"
#include "semphr.h"

typedef struct {
	unsigned char ucFreq;
	unsigned char ucPos;
} LedParams_t;

xSemaphoreHandle xLedSemaphore;

void Pulse_LED0( void *pvParameters ){
	while(1){
		xSemaphoreTake(xLedSemaphore, portMAX_DELAY);
		Led_Toggle(0);
		vTaskDelay(100);
		Led_Toggle(0);
	}
}

void PulseTrigger( void *pvParameters ){
	while(1){
		xSemaphoreGive(xLedSemaphore);
		vTaskDelay(1000);
	}
}

void DelayedPulseTrigger( void *pvParameters ){
	vTaskDelay(333);
	
	while(1){
		xSemaphoreGive(xLedSemaphore);
		vTaskDelay(333);
	}
}

int main( void )
{
	Led_Init();
	Led_Toggle(0);
	vSemaphoreCreateBinary(xLedSemaphore);
	
	xTaskCreate(PulseTrigger, NULL , 100 , NULL, 2 , NULL );
	xTaskCreate(DelayedPulseTrigger, NULL, 100, NULL, 2, NULL);
	xTaskCreate(Pulse_LED0,  NULL , 100 , NULL , 2 , NULL );
	vTaskStartScheduler();
	
	while(1);
}
