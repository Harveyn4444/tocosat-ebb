#ifndef _NMEA_H
#define _NMEA_H

//Global variables
//They are declared here but need to be defined in a .c file
#include <stdint.h>   //C99 allows for definitions like uint8_t
#include <stdio.h>
#include "config.h"
#include "pico/stdlib.h"	//Default pico lib
#include <string.h>


#ifdef __cplusplus
extern "C" {
#endif

void process_gps_data(GPSData *gps_data);
bool parse_nmea_gps(char *nmea_string, GPSData *gps_data);
bool validate_nmea_checksum(char *nmea_string);

void convert_nmea_to_decimal(char *nmea_coord, float *decimal_coord);

void on_uart_rx(void);
static bool ReadFromBuffer(uint8_t *data);

#ifdef __cplusplus
}
#endif


#endif