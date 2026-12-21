#ifndef _MPU6050_H
#define _MPU6050_H

#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum{
    ACC_2G = 0,
    ACC_4G = 1,
    ACC_8G = 2,
    ACC_16 = 3,
} mpu6050_acc_range;

typedef enum{
    RATE_250_DEG_S = 0,
    RATE_500_DEG_S = 1,
    RATE_1000_DEG_S = 2,
    RATE_2000_DEG_S = 3,
} mpu6050_gyro_range;


// typedef enum{
//     i2c_inst_t i2c_inst;
//     uint8_t i2c_address;


// } mpu6050_config;






void mpu6050_reset(i2c_inst_t *i2c_inst , uint8_t device_address );

//Test will improve later
void mpu6050_config_gyro(i2c_inst_t *i2c_inst , uint8_t device_address, mpu6050_gyro_range gyro_range);
void mpu6050_config_dlpf(i2c_inst_t *i2c_inst , uint8_t device_address, uint8_t config);


void mpu6050_read_raw(i2c_inst_t *i2c_inst , uint8_t device_address, int16_t accel[3], int16_t gyro[3], int16_t *temp);

void mpu6050_read_acceleration(i2c_inst_t *i2c_inst , uint8_t device_address, int16_t accel[3]);
void mpu6050_read_gyro(i2c_inst_t *i2c_inst , uint8_t device_address, int16_t gyro[3]);
uint8_t mpu6050_read_register(i2c_inst_t *i2c_inst, uint8_t device_address, uint8_t register_address);

#ifdef __cplusplus
}
#endif


#endif