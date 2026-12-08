#include "FreeRTOS.h"
#include "task.h"
#include "led.h"
#include "semphr.h"

typedef struct {
	unsigned char ucFreq;
	unsigned char ucPos;
} LedParams_t;

xSemaphoreHandle xLedSemaphore;

void Pulse_LED( void *pvParameters ){
	unsigned char ucLedPos;
	
	while(1){
		xSemaphoreTake(xLedSemaphore, portMAX_DELAY);
		ucLedPos = *(unsigned char*)pvParameters;
		Led_Toggle(ucLedPos);
		vTaskDelay(100);
		Led_Toggle(ucLedPos);
	}
}

void PulseTrigger( void *pvParameters ){
	unsigned char* ucLedPos;
	
	while(1){
		ucLedPos = (unsigned char*)pvParameters;
		if(*ucLedPos == 0)
			*ucLedPos = 1;
		else
			*ucLedPos = 0;
			
		xSemaphoreGive(xLedSemaphore);
		vTaskDelay(1000);
	}
}

int main( void )
{
	unsigned char ucLedPos = 0;
	Led_Init();
	Led_Toggle(0);
	vSemaphoreCreateBinary(xLedSemaphore);
	
	xTaskCreate(PulseTrigger, NULL , 100 , &ucLedPos, 2 , NULL );
	xTaskCreate(Pulse_LED, NULL, 100, &ucLedPos, 2, NULL );
	vTaskStartScheduler();
	
	while(1);
}
