#ifndef _INA219_H
#define _INA219_H

//Global variables
//They are declared here but need to be defined in a .c file
#include <stdint.h>   //C99 allows for definitions like uint8_t
#include <stdio.h>
// #include "config.h"
#include "pico/stdlib.h"	//Default pico lib
#include "hardware/i2c.h"


#ifdef __cplusplus
extern "C" {
#endif


#define I2C_ADDRESS  0x40

// INA219 register addresses
#define REG_CONFIG      0x00
#define REG_SHUNTVOLT   0x01
#define REG_BUSVOLT     0x02
#define REG_POWER       0x03
#define REG_CURRENT     0x04
#define REG_CALIBRATION 0x05

// CONFIG: 16V bus range, gain ÷1 (±40mV shunt), 12-bit 32-sample averaging, continuous bus+shunt
// bit13=0 (16V), bits[12:11]=00 (÷1), bits[10:7]=0xD (32S), bits[6:3]=0xD (32S), bits[2:0]=7
#define CONFIG_VALUE 0x06EFu

// Calibration for 0.1 Ω shunt resistor (Adafruit INA219 breakout default), 400 mA maximum current
// CAL = 0.04096 / (current_lsb_A × rshunt) = 0.04096 / (0.0001 × 0.1) = 4096
#define CALIBRATION_VALUE 4096u
#define CURRENT_LSB_MA    0.1f   // 0.04096 / (4096 × 0.1 Ω) × 1000 mA/LSB
#define POWER_LSB_MW      2.0f   // 20 × CURRENT_LSB_MA mW/LSB

// Shunt voltage: signed 16-bit, 10 µV/LSB = 0.01 mV/LSB
// Bus voltage: bits [15:3], 4 mV/LSB; bit 1 = conversion ready, bit 0 = math overflow
#define VSHUNT_LSB_MV  0.01f
#define VBUS_LSB_MV    4.0f
#define BUSVOLT_OVF    0x01u

//Set config
//
// void ina219_config(void);
void ina219_config(i2c_inst_t *i2c_inst , uint8_t device_address);
void ina219_calibrate(i2c_inst_t *i2c_inst , uint8_t device_address);

//Read Current
//Read Bus voltage
//Read power
float ina219_read_shunt(i2c_inst_t *i2c_inst , uint8_t device_address);
float ina219_read_bus(i2c_inst_t *i2c_inst , uint8_t device_address);
float ina219_read_current(i2c_inst_t *i2c_inst , uint8_t device_address);
float ina219_read_power(i2c_inst_t *i2c_inst , uint8_t device_address);
  

#ifdef __cplusplus
}
#endif


#endif