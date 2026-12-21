/*
    MPU6050
    Taken and adapted from: https://github.com/raspberrypi/pico-examples/blob/master/i2c/mpu6050_i2c/mpu6050_i2c.c
*/


#include <stdio.h>
#include <stdint.h>   //C99 allows for definitions like uint8_t

#include "inc/ina219.h"
#include "pico/stdlib.h"	//Default pico lib
#include "hardware/i2c.h"

#define SDA_PIN 14
#define SCL_PIN 15
// #define SDA_PIN 8
// #define SCL_PIN 9
#define INA219_ADDRESS 0x40

void init(void);

int main(){
   // msSinceBoot = to_ms_since_boot(get_absolute_time());

    //Init I2C and Pins
    init();

    for (uint8_t addr = 0x08; addr < 0x78; addr++) {
    uint8_t rx;
    if (i2c_read_timeout_us(i2c1, addr, &rx, 1, false, 5000) >= 0)
        printf("Found device at 0x%02X\n", addr);
}
printf("Scan done\n");
    printf("INA219 test code\n");

    //Start Initial Talking to INA219
    ina219_config(i2c1 , INA219_ADDRESS);
    ina219_calibrate(i2c1 , INA219_ADDRESS);

    printf("Success \n");

    while(1){
        //Talk to sensor
        float bus_voltage = ina219_read_bus(i2c1, INA219_ADDRESS);
        printf("Bus Voltage: %0.2f V\n" , bus_voltage);

        float shunt_voltage = ina219_read_shunt(i2c1, INA219_ADDRESS); 
        printf("Shunt Voltage: %0.2f V\n" , shunt_voltage);

        float power = ina219_read_power(i2c1, INA219_ADDRESS);
        printf("Power %0.2f mW\n" , power);

        float current = ina219_read_current(i2c1, INA219_ADDRESS);
        printf("Current: %0.2f A\n" , current);

        printf("------------------\n");
        



        //WHat do i want all of stuff to look like?
        //I want to create a s ingle repo with all Tocosat drivers in 
        //Call it tocosat-drivers-rp2040
        // Also libs can/will be seperate but maybe migrate everything to this? or thi sitself it a submodule include other libs?


        //Output sensor

        //delay 500 ms
        sleep_ms(500);
    }
    return 0;
}

void init(void){
    stdio_init_all();

    sleep_ms(3000);  // Wait 3 seconds for USB serial to enumerate


	//Initialise I2C port at 400 kHz
    i2c_init(i2c1, 400 * 1000);
    // Initialise I2C pins
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);

    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);
}