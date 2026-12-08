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

void Pulse_LED1( void *pvParameters ){
	while(1){
		xSemaphoreTake(xLedSemaphore, portMAX_DELAY);
		Led_Toggle(1);
		vTaskDelay(100);
		Led_Toggle(1);
	}
}

void PulseTrigger( void *pvParameters ){
	while(1){
		xSemaphoreGive(xLedSemaphore);
		vTaskDelay(1000);
	}
}

int main( void )
{
	Led_Init();
	Led_Toggle(0);
	vSemaphoreCreateBinary(xLedSemaphore);
	
	xTaskCreate(PulseTrigger, NULL , 100 , NULL, 2 , NULL );
	xTaskCreate(Pulse_LED1, NULL, 100, NULL, 2, NULL);
	xTaskCreate(Pulse_LED0,  NULL , 100 , NULL , 2 , NULL );
	vTaskStartScheduler();
	
	while(1);
}
