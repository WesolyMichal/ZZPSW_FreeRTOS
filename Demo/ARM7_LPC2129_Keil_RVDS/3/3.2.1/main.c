#include "FreeRTOS.h"
#include "task.h"
#include "led.h"

typedef struct {
	unsigned char ucFreq;
	unsigned char ucPos;
} LedParams_t;

void LedBlink( void *pvParameters ){
	unsigned char ucFreq;
	unsigned char ucLedPos;
	
	while(1){
		ucFreq = ((LedParams_t*)pvParameters)->ucFreq;
		ucLedPos = ((LedParams_t*)pvParameters)->ucPos;
		Led_Toggle(ucLedPos);
		vTaskDelay((1000/ucFreq)/2);
	}
}

void LedCtrl( void *pvParameters ){
	xTaskHandle pxBlinkHandle = *(xTaskHandle*)pvParameters;
	
	while(1){
		vTaskResume(pxBlinkHandle);
		vTaskDelay(1000);
		vTaskSuspend(pxBlinkHandle);
		vTaskDelay(1000);
	}
}

int main( void )
{
	xTaskHandle xLedBlinkHandle;
	
	LedParams_t sLedParams;
	sLedParams.ucPos = 0;
	sLedParams.ucFreq = 10;
	
	Led_Init();
	
	xTaskCreate(LedBlink, NULL , 100 , &sLedParams, 2 , &xLedBlinkHandle);
	xTaskCreate(LedCtrl,  NULL , 100 , &xLedBlinkHandle, 2 , NULL );
	vTaskStartScheduler();
	
	while(1);
}
