#ifndef _ADS1115_H
#define _ADS1115_H

//Global variables
//They are declared here but need to be defined in a .c file
#include <stdint.h>   //C99 allows for definitions like uint8_t
#include <stdio.h>

#include "pico/stdlib.h"	//Default pico lib
#include "hardware/i2c.h"


#ifdef __cplusplus
extern "C" {
#endif

// Table 8-3 pg. 25, from ads1115 datasheet 
typedef enum{
    MUX_AIN0_AIN1   = 0b000,
    MUX_AIN0_AIN3   = 0b001,
    MUX_AIN1_AIN3   = 0b010,
    MUX_AIN2_AIN3   = 0b011,
    MUX_AIN0_GND    = 0b100,
    MUX_AIN1_GND    = 0b101,
    MUX_AIN2_GND    = 0b110,
    MUX_AIN3_GND    = 0b111
} ADS_INPUT;


void ads1115_write_config(i2c_inst_t *i2c_inst , uint8_t device_address);
int16_t ads1115_read_conversion(i2c_inst_t *i2c_inst , uint8_t device_address);

int16_t ads1115_read(i2c_inst_t *i2c_inst , uint8_t device_address, ADS_INPUT measurement_input);

#ifdef __cplusplus
}
#endif


#endif