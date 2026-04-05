#include "Trapezoidal_AD.h"

/*

	梯形加减速算法：
	1.定制的，用在目标中，其实就是把位置目标变线性
	2.适用于对响应要求不高，但是对稳定要求高的地方

*/



// 初始化梯形加减速结构体
void trapezoidal_init(TrapezoidalMotion *motion, float acceleration, float deceleration) {
    motion->acceleration = acceleration;
    motion->deceleration = deceleration;
		motion->distance=0.f;
    motion->accelerating = true;
    motion->decelerating = false;
}

// 定时器中断处理函数
float trapezoidal_interrupt(TrapezoidalMotion *motion,float distance_current,float distance_set) 
{	
	  if (motion == NULL )
    {        
			return 0;
    }	
		
	// 更新剩余距离
    motion->distance = distance_set-distance_current;
 
    // 判断是否需要开始减速
    if (motion->distance<0) 
			{
        motion->accelerating = false;
        motion->decelerating = true;
			}
			
		else if(motion->distance>0) 
			{
        motion->accelerating = true;
        motion->decelerating = false;			
			}
		else
			{
				motion->accelerating = false;
        motion->decelerating = false;				
			}                                                                                      

    // 加速阶段
    if (motion->accelerating) 
			{

				if(motion->distance>motion->acceleration)
					return  distance_current+motion->acceleration;
				
				else
					return  distance_set;
										
			}
    // 减速阶段
    else if (motion->decelerating) 
			{

				if(motion->distance<motion->decelerating)
					return  distance_current-motion->acceleration;
				
				else
					return  distance_set;
										   			
       }
			
		else 
			return distance_set;

}


