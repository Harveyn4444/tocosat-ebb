#include "ads1115.h"


// Registers
static const uint8_t REG_CONVERSION = 0x00; // contains the result of the last conversion
static const uint8_t REG_CONFIG = 0x01; // Used to change the ADS111x operating modes and query the status of the device.
static const uint8_t REG_Lo_thresh = 0x02;
static const uint8_t REG_Hi_thresh = 0x03; // Set the threshold values used for the comparator function

// Will make a long list of this in .h
#define MUX_AIN0_GND 0b100 // AINP = AIN0, AINN = GND
#define PGA_4_096V 0b001   // FSR = +/-4.096V
#define DR_128SPS 0b100

// Deault Config Hardcoded for now
#define CONFIG_MSB 0b01000010 // OS=0, MUX=100, PGA=001, MODE=0
#define CONFIG_LSB 0b10000011 // DR=100, CMODE=0, CPOL=0, CLAT=0, CQUE=11


void ads1115_write_config(i2c_inst_t *i2c_inst , uint8_t device_address){
    uint8_t buffer[3] = {REG_CONFIG, CONFIG_MSB, CONFIG_LSB};
    
    i2c_write_blocking(i2c_inst, device_address, buffer, 3, false);
}

int16_t ads1115_read_conversion(i2c_inst_t *i2c_inst , uint8_t device_address){
	uint8_t buffer[2] = {0};

    uint8_t reg = REG_CONVERSION;
    i2c_write_blocking(i2c_inst, device_address, &reg, 1, false);

    i2c_read_blocking(i2c_inst, device_address, buffer, 2, false);
    int16_t raw_value = (int16_t)((buffer[0] << 8) | buffer[1]);

    return raw_value;
}

int16_t ads1115_read(i2c_inst_t *i2c_inst , uint8_t device_address, ADS_INPUT measurement_input){
    uint8_t config_msb = CONFIG_MSB;
    
    // 01110000 Mask is 0x70
    config_msb &= ~(0x70);
    config_msb |= ((uint8_t)measurement_input << 4);
    
    // Rewrite config
    uint8_t buffer[3] = {REG_CONFIG, config_msb, CONFIG_LSB};
    i2c_write_blocking(i2c_inst, device_address, buffer, 3, false);

    //The start a reading
    uint8_t reg = REG_CONVERSION;
    i2c_write_blocking(i2c_inst, device_address, &reg, 1, false);

    // Temporary Delay
    sleep_ms(20);

    i2c_read_blocking(i2c_inst, device_address, buffer, 2, false);
    int16_t raw_value = (int16_t)((buffer[0] << 8) | buffer[1]);

    return raw_value;
}