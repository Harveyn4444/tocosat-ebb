/*
    MPU6050
    Taken and adapted from: https://github.com/raspberrypi/pico-examples/blob/master/i2c/mpu6050_i2c/mpu6050_i2c.c
*/


#include <stdio.h>
#include <stdint.h>   //C99 allows for definitions like uint8_t

#include "config.h"
#include "pico/stdlib.h"	//Default pico lib

#include "inc/mpu6050.h"

uint32_t reading_counter = 0;
// uint16_t previous_telemetry_update = 0;
// uint16_t housekeeping_telemetry_interval = 100;

#define SENS_MPU6050_ADDR 0x69

float dlpf_alpha = 0.3;


bool idle_state_started = false;
void init(void);

int main(){
    msSinceBoot = to_ms_since_boot(get_absolute_time());
    init();

    // Take an initil Reading

    while(1){
        msSinceBoot = to_ms_since_boot(get_absolute_time());


        //Read data and handle
        if( (uint64_t)( msSinceBoot - previous_telemetry_update) >= housekeeping_telemetry_interval){
            

            mpu6050_read_raw(i2c0, SENS_MPU6050_ADDR, acceleration, gyro, &temp);
            printf("%d,%d,%d,%d,", reading_counter, acceleration[0], acceleration[1], acceleration[2]);
// Applying Filter
        acceleration_f[0] = acceleration_f[0] - ( dlpf_alpha * (acceleration_f[0] - acceleration[0]));
        acceleration_f[1] = acceleration_f[1] - ( dlpf_alpha * (acceleration_f[1] - acceleration[1]));
        acceleration_f[2] = acceleration_f[2] - ( dlpf_alpha * (acceleration_f[2] - acceleration[2]));

        printf("%d,%d,%d\n", acceleration_f[0], acceleration_f[1], acceleration_f[2]);


            //mpu6050_read_acceleration(i2c0, SENS_MPU6050_ADDR, acceleration);
            //float accX = acceleration[0] / 16384.0f;    // te .0f means to divide as a float casts the other value to a float temorarliy
            // /printf("Acc. X = %.3fg" , accX);
            reading_counter++;
            previous_telemetry_update = msSinceBoot;
        }

    }
    return 0;
}


void init(void){
    stdio_init_all();

    sleep_ms(3000);  // Wait 3 seconds for USB serial to enumerate

	//Initialise I2C port at 400 kHz
    i2c_init(i2c0, 400 * 1000);
    // Initialise I2C pins
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);

    //Init MPU6050
    mpu6050_reset(i2c0 , SENS_MPU6050_ADDR);

}