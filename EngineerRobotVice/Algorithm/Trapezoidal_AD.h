#ifndef TRAPEZOIDAL_AD_H
#define TRAPEZOIDAL_AD_H

#include <stdio.h>
#include <stdbool.h>
// 梯形加减速结构体
typedef struct {
    float acceleration;  // 加速度
    float deceleration;  // 减速度
		float	distance;
    bool accelerating;    // 是否正在加速
    bool decelerating;    // 是否正在减速
} TrapezoidalMotion;

float trapezoidal_interrupt(TrapezoidalMotion *motion,float distance_current,float distance_set); 

void trapezoidal_init(TrapezoidalMotion *motion, float acceleration, float deceleration);



#endif
