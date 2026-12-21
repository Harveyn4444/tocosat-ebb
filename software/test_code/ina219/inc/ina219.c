#include "ina219.h"

#include <stdio.h>
#include "pico/stdlib.h"

void ina219_config(i2c_inst_t *i2c_inst , uint8_t device_address){
    //Want a way to set and control this
    
    uint8_t buf[] = {REG_CONFIG, (uint8_t)(CONFIG_VALUE >> 8) , (uint8_t)(CONFIG_VALUE & 0xFF)};
    i2c_write_blocking(i2c_inst, device_address, buf, 3, false);

}

void ina219_calibrate(i2c_inst_t *i2c_inst , uint8_t device_address){
    //Agian way to set and control the calibration value
    uint8_t buf[] = {REG_CALIBRATION, (uint8_t)(CALIBRATION_VALUE >> 8) , (uint8_t)(CALIBRATION_VALUE & 0xFF)};
    i2c_write_blocking(i2c_inst, device_address, buf, 3, false);

}

float ina219_read_shunt(i2c_inst_t *i2c_inst , uint8_t device_address){
    uint8_t buffer[2] = {0};

    // Write to init a read
    uint8_t reg = REG_SHUNTVOLT;
    i2c_write_blocking(i2c_inst, device_address, &reg, 1, false);

    i2c_read_blocking(i2c_inst, device_address, buffer, 1, false);

    // Shunt voltage: 10 µV/LSB, signed
    float vshunt_mv = (int16_t)buffer[0] * VSHUNT_LSB_MV;

    return vshunt_mv;
}


float ina219_read_bus(i2c_inst_t *i2c_inst , uint8_t device_address){
    uint8_t buffer[2] = {0};

    // Write to init a read
    uint8_t reg = REG_BUSVOLT;
    i2c_write_blocking(i2c_inst, device_address, &reg, 1, false);

    // Bus voltage: bits [15:3] at 4 mV/LSB; bit 0 is the math overflow flag
    i2c_read_blocking(i2c_inst, device_address, buffer, 2, false);
 
    uint16_t bus_raw = (buffer[0] << 8) | buffer[1];

    float vbus_v = (bus_raw >> 3) * VBUS_LSB_MV / 1000.0f;

    return vbus_v;
}

float ina219_read_current(i2c_inst_t *i2c_inst , uint8_t device_address){
    uint8_t buffer[2] = {0};

    // Write to init a read
    uint8_t reg = REG_CURRENT;
    i2c_write_blocking(i2c_inst, device_address, &reg, 1, false);
    
    i2c_read_blocking(i2c_inst, device_address, buffer, 2, false);
    int16_t current_raw = (buffer[0] << 8) | buffer[1];

    float ma = (int16_t)current_raw * CURRENT_LSB_MA;

    return ma;
}
   
float ina219_read_power(i2c_inst_t *i2c_inst , uint8_t device_address){
    uint8_t buffer[2] = {0};

    // Write to init a read
    uint8_t reg = REG_POWER;
    i2c_write_blocking(i2c_inst, device_address, &reg, 1, false);
    
    i2c_read_blocking(i2c_inst, device_address, buffer, 1, false);
    uint16_t power_raw = (buffer[0] << 8) | buffer[1];

    float mw = power_raw * POWER_LSB_MW;

    return mw;
}
