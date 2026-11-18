#ifndef _MPU6050_H
#define _MPU6050_H

#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

void mpu6050_reset(); // I want to pass i2c inst and address 
void mpu6050_read_raw();

#ifdef __cplusplus
}
#endif


#endif