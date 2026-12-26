#ifndef _CONFIG_H
#define _CONFIG_H

//Global variables
//They are declared here but need to be defined in a .c file
#include <stdint.h>   //C99 allows for definitions like uint8_t
#include <stdio.h>
#include "pico/stdlib.h"	//Default pico lib

#ifdef __cplusplus
extern "C" {
#endif



typedef enum {
    STARTUP = 0,
    IDLE = 1,
    HOUSEKEEPING = 2,

    ERROR = 99
} SPACECRAFT_STATE;

// uint8_t spacecraft_state = 0;

extern SPACECRAFT_STATE spacecraft_state;

#define SDA0_PIN 8
#define SCL0_PIN 9
#define SDA1_PIN 14
#define SCL1_PIN 15


#define LED_PIN_1 26
#define LED_PIN_2 27 

extern uint8_t LED_1_state;
extern uint8_t LED_2_state;


// time
extern uint64_t msSinceBoot;
extern uint64_t idle_start_timestamp;
extern uint64_t idle_state_update_timestamp;

//Sensors
#define MAIN_LM75_ADDR 0x4C

#define MAIN_RTC_ADDR 0x68
#define SENS_MPU6050_ADDR 0x69

#define POWER_INA219_ADDRESS 0x40
#define INA219_I2C i2c1

#define POWER_ADS1115_ADDRESS 0x48

// Housekeeping Telemetry
extern uint16_t housekeeping_telemetry_interval;
extern uint64_t previous_telemetry_update;
extern uint16_t housekeeping_counter;
extern float main_onboard_temperature;

//Time
extern uint8_t raw_time[7];
extern int real_time[7];


// Temporary Variable for this example
extern float pico_internal_temperature;

//IMU Readings
extern int16_t acceleration[3], gyro[3], temp;
extern int16_t acceleration_f[3], gyro_f[3];
extern float dlpf_alpha;

typedef struct
{
    float latitude;
    float longitude;
    bool is_valid;
} GPSData;

extern GPSData gps_data;

#define UART_ID uart0
#define BAUD_RATE 9600
#define UART_TX_PIN 0
#define UART_RX_PIN 1
#define MAX_NMEA_LENGTH 256

#ifdef __cplusplus
}
#endif


#endif