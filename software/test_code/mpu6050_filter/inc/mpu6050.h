#ifndef _MPU6050_H
#define _MPU6050_H

#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

void mpu6050_reset(i2c_inst_t *i2c_inst , uint8_t device_address );
void mpu6050_read_raw(i2c_inst_t *i2c_inst , uint8_t device_address, int16_t accel[3], int16_t gyro[3], int16_t *temp);

void mpu6050_read_acceleration(i2c_inst_t *i2c_inst , uint8_t device_address, int16_t accel[3]);
uint8_t mpu6050_read_register(i2c_inst_t *i2c_inst, uint8_t device_address, uint8_t register_address);

#ifdef __cplusplus
}
#endif


#endif