#include "BSP_ADC.h"

/*
  温馨提示：
	1.ADC采样周期不要太小，血的教训【微笑】 【微笑】。
	2.ADC与陀螺仪的优先级要注意
	3.单片机芯片运行过快，一直处于高负荷状态下会导致debug
*/
uint16_t adc_values[2];  // 用于存储ADC转换结果

uint8_t num=0;


void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
	
{  
	
  if (hadc->Instance == ADC1)
  {
    // 获取当前通道的转换结果
//		if(num>1)
//			num=0;
    adc_values[0] = HAL_ADC_GetValue(hadc);
//		num++;

   }

	
	 if (hadc->Instance == ADC2)
  {
    // 获取当前通道的转换结果

    adc_values[1] = HAL_ADC_GetValue(hadc);

   }
	
	 	  HAL_ADC_Start_IT(&hadc1);  // 启动中断模式转换

	 	  HAL_ADC_Start_IT(&hadc2);  // 启动中断模式转换

  
}




