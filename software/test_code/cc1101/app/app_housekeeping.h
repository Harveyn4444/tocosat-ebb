#ifndef _APP_HOUSEKEEPING_H
#define _APP_HOUSEKEEPING_H

#include <stdint.h>
#include <math.h>
#include "../inc/config.h"
#include "../inc/adc.h"
#include "../libs/pico-lm75/lm75.h"
#include "../inc/pcf8523.h"
#include "../inc/nmea.h"
#include "../inc/mpu6050.h"
#include "../inc/ina219.h"
#include "../inc/ads1115.h"

#ifdef __cplusplus
extern "C" {
#endif


SPACECRAFT_STATE app_housekeeping(void);


// Helper function to calculate temperature from thermistor
float calculate_thermistor_temperature(float voltage);

#ifdef __cplusplus
}
#endif


#endif