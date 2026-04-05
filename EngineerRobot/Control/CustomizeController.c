#include "CustomizeController.h"


void Data_Receive(uint8_t *Data)
{
	 if(Data == NULL)
		 {
			return;
		 }
	if(Data[0]==0xa5)
	{
		
		if (verify_CRC8_check_sum(&Data[3],Data[1]))
		 {
			 
			 
		 }
		
	}
		
	
}


void CC_EndEffector_Send(void)
{
	
}

 void CC_LRE_Send(void)
 {
	 
	 
 }

void CC_RobotArm_Send(uint8_t state)
 {
	 
	 
 }
 

 

 
 