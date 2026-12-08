#include "FreeRTOS.h"
#include "task.h"
#include "led.h"

void LedBlink( void *pvParameters ){
	unsigned char ucFreq;
	
	while(1){
		Led_Toggle(0);
		ucFreq = *((unsigned char*)pvParameters);
		vTaskDelay((1000/ucFreq)/2);
	}
}

void LedCtrl( void *pvParameters ){
	unsigned char* ucpSetFreq = (unsigned char*)pvParameters;
	
	while(1){
		*ucpSetFreq = 10;
		vTaskDelay(1000);
		*ucpSetFreq = 20;
		vTaskDelay(1000);
	}
}

int main( void )
{
	unsigned char ucBlinkingFreq = 10;
	Led_Init();
	
	xTaskCreate(LedBlink, NULL , 100 , &ucBlinkingFreq, 2 , NULL );
	xTaskCreate(LedCtrl,  NULL , 100 , &ucBlinkingFreq, 2 , NULL );
	vTaskStartScheduler();
	
	while(1);
}
