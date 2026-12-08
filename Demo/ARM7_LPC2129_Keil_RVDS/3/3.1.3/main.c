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
	LedParams_t* spLedParams = (LedParams_t*)pvParameters;
	
	while(1){
		spLedParams->ucFreq = 10;
		vTaskDelay(1000);
		spLedParams->ucFreq = 20;
		vTaskDelay(1000);
		if(spLedParams->ucPos==0)
			spLedParams->ucPos = 1;
		else
			spLedParams->ucPos = 0;
	}
}

int main( void )
{
	LedParams_t sLedParams;
	sLedParams.ucPos = 0;
	sLedParams.ucFreq = 10;
	Led_Init();
	
	xTaskCreate(LedBlink, NULL , 100 , &sLedParams, 2 , NULL );
	xTaskCreate(LedCtrl,  NULL , 100 , &sLedParams, 2 , NULL );
	vTaskStartScheduler();
	
	while(1);
}
