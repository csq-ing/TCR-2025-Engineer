#include <stdio.h>
#include "KalmanFilter.h"

// 卡尔曼滤波器结构体
typedef struct {
    float q;  // 过程噪声协方差
    float r;  // 测量噪声协方差
    float x;  // 状态估计值
    float p;  // 估计误差协方差
    float k;  // 卡尔曼增益
} KalmanFilter;

// 初始化卡尔曼滤波器
void KalmanFilter_Init(KalmanFilter *kf, float q, float r, float initial_x, float initial_p) {
    kf->q = q;
    kf->r = r;
    kf->x = initial_x;
    kf->p = initial_p;
}

// 卡尔曼滤波更新
float KalmanFilter_Update(KalmanFilter *kf, float measurement) 
	{
    // 预测步骤
    kf->p = kf->p + kf->q;

		// 计算卡尔曼增益
    // 卡尔曼增益用于确定在更新状态估计值时，应该给予测量值和预测值多大的权重
    // 当测量噪声协方差较大时，卡尔曼增益较小，更相信预测值
    // 当估计误差协方差较大时，卡尔曼增益较大，更相信测量值
    kf->k = kf->p / (kf->p + kf->r);

    // 更新估计值
    kf->x = kf->x + kf->k * (measurement - kf->x);

    // 更新估计误差协方差
    kf->p = (1 - kf->k) * kf->p;

    return kf->x;
}




