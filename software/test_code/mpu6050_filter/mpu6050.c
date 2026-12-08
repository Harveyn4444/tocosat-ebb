/*
    MPU6050
    Taken and adapted from: https://github.com/raspberrypi/pico-examples/blob/master/i2c/mpu6050_i2c/mpu6050_i2c.c

    This example is implementing a complementary Filter

    - Take a raw acc reading. 
    - Filter it (Low Pass filter)
    - Estimate pitch and roll form the equations
    - Take a raw gyro reading 
    - Filter it (Low pass Filter)
    - Transform gyro body rates to euler rates
    - Combine the estimates for the euler angles
*/
#include <stdio.h>
#include <stdint.h>   //C99 allows for definitions like uint8_t
#include <math.h>

#include "config.h"
#include "pico/stdlib.h"	//Default pico lib

#include "inc/mpu6050.h"

uint32_t reading_counter = 0;
uint32_t delta_time = 0;
// uint16_t previous_telemetry_update = 0;
// uint16_t housekeeping_telemetry_interval = 100;

#define SENS_MPU6050_ADDR 0x69

#define g 9.80665
#define RAD_2_DEG 180/M_PI
#define DEG_2_RAD M_PI/180

float dlpf_alpha_acc = 0.15;
float dlpf_alpha_gyro = 0.15;
float comp_alpha = 0.05;

bool idle_state_started = false;
void init(void);

int main(){
    msSinceBoot = to_ms_since_boot(get_absolute_time());
    init();

    // Take an initil Reading

    while(1){
        msSinceBoot = to_ms_since_boot(get_absolute_time());

        //Take an inital euler estimation using the accelerometer
        mpu6050_read_raw(i2c0, SENS_MPU6050_ADDR, acceleration_raw, gyro_raw, &temp);
        // Filtering Acc data
        acceleration_f[0] = (dlpf_alpha_acc * acceleration_raw[0]) + ( ( 1 - dlpf_alpha_acc) * acceleration_f_prev[0] );
        acceleration_f[1] = (dlpf_alpha_acc * acceleration_raw[1]) + ( ( 1 - dlpf_alpha_acc) * acceleration_f_prev[1] );
        acceleration_f[2] = (dlpf_alpha_acc * acceleration_raw[2]) + ( ( 1 - dlpf_alpha_acc) * acceleration_f_prev[2] );

        acceleration_f_prev[0] = acceleration_f[0];
        acceleration_f_prev[1] = acceleration_f[1];
        acceleration_f_prev[2] = acceleration_f[2];
        acceleration_f_ms[0] = (acceleration_f[0] / 16384.0f) * g;
        acceleration_f_ms[1] = (acceleration_f[1] / 16384.0f) * g;
        acceleration_f_ms[2] = (acceleration_f[2] / 16384.0f) * g;

        float roll_estimate_acc = atan( acceleration_f_ms[1] / acceleration_f_ms[2]);
        float pitch_estimate_acc = asin( acceleration_f_ms[0] / g);

        float roll_estimate_gyro = roll_estimate_acc;   // Inital guess using only the Acc for the integration
        float pitch_estimate_gyro = pitch_estimate_acc;
        float phi_roll_estimate_prev = 0;
        float theta_pitch_estimate_prev = 0;



        //Read data and handle
        if( (uint64_t)( msSinceBoot - previous_telemetry_update) >= housekeeping_telemetry_interval){
            delta_time = msSinceBoot - previous_telemetry_update;

            // Read raw gyro and Acc data
            mpu6050_read_raw(i2c0, SENS_MPU6050_ADDR, acceleration_raw, gyro_raw, &temp);
            printf("%d,%d,%d,%d,", reading_counter, acceleration_raw[0], acceleration_raw[1], acceleration_raw[2]);
            // Applying Low Pass Flter Filter
            // acceleration_f[0] = acceleration_f[0] - ( dlpf_alpha * (acceleration_f[0] - acceleration[0]));
            // acceleration_f[1] = acceleration_f[1] - ( dlpf_alpha * (acceleration_f[1] - acceleration[1]));
            // acceleration_f[2] = acceleration_f[2] - ( dlpf_alpha * (acceleration_f[2] - acceleration[2]));
            
            // Filtering Acc data
            acceleration_f[0] = (dlpf_alpha_acc * acceleration_raw[0]) + ( ( 1 - dlpf_alpha_acc) * acceleration_f_prev[0] );
            acceleration_f[1] = (dlpf_alpha_acc * acceleration_raw[1]) + ( ( 1 - dlpf_alpha_acc) * acceleration_f_prev[1] );
            acceleration_f[2] = (dlpf_alpha_acc * acceleration_raw[2]) + ( ( 1 - dlpf_alpha_acc) * acceleration_f_prev[2] );

            acceleration_f_prev[0] = acceleration_f[0];
            acceleration_f_prev[1] = acceleration_f[1];
            acceleration_f_prev[2] = acceleration_f[2];

            // Filtering Gyro data
            gyro_f[0] = (dlpf_alpha_gyro * gyro_raw[0]) + ( ( 1 - dlpf_alpha_gyro) * gyro_f_prev[0] );
            gyro_f[1] = (dlpf_alpha_gyro * gyro_raw[1]) + ( ( 1 - dlpf_alpha_gyro) * gyro_f_prev[1] );
            gyro_f[2] = (dlpf_alpha_gyro * gyro_raw[2]) + ( ( 1 - dlpf_alpha_gyro) * gyro_f_prev[2] );

            gyro_f_prev[0] = gyro_f[0];
            gyro_f_prev[1] = gyro_f[1];
            gyro_f_prev[2] = gyro_f[2];

            // Estimating Euler Angles using Acc
            // Need to convert Raw acc to ms-1
            acceleration_f_ms[0] = (acceleration_f[0] / 16384.0f) * g;
            acceleration_f_ms[1] = (acceleration_f[1] / 16384.0f) * g;
            acceleration_f_ms[2] = (acceleration_f[2] / 16384.0f) * g;

            roll_estimate_acc = atanf( acceleration_f_ms[1] / acceleration_f_ms[2]);
            pitch_estimate_acc = asinf( acceleration_f_ms[0] / g);

            gyro_f_rads[0] = (gyro_f[0] / 131) * DEG_2_RAD; // 131 is the LSB for +- 250 deg/s on default gyro config 
            gyro_f_rads[1] = (gyro_f[1] / 131) * DEG_2_RAD;
            gyro_f_rads[2] = (gyro_f[2] / 131) * DEG_2_RAD;

            //For first one x_estimates_gyro can be 0, here they were estimated with acc - testing

            float phi_roll_dot = gyro_f_rads[0] + (gyro_f_rads[1]*sinf(roll_estimate_gyro)*tanf(pitch_estimate_gyro)) + (gyro_f_rads[2]*cosf(roll_estimate_gyro)*tanf(pitch_estimate_gyro));
            float theta_pitch_dot = (gyro_f_rads[2] * cosf(roll_estimate_gyro)) - (gyro_f_rads[2] * sinf(pitch_estimate_gyro));

            float dt = delta_time / 1000.0f; // milliseconds to seconds
            roll_estimate_gyro += phi_roll_dot * dt;
            pitch_estimate_gyro += theta_pitch_dot * dt;
            
            // Next step is complementary filter
            //Need complementary filter alpha 0.05
            // Phi_roll_estimate_comp = (acc_estimate * a) + (1-a)(previous_angle estimate_comp + roll_estimmate_gyro);
           
            float phi_roll_estimate = (roll_estimate_acc * comp_alpha) + ((1 - comp_alpha)*(phi_roll_estimate_prev + roll_estimate_gyro));
            phi_roll_estimate_prev = phi_roll_estimate;
            
            float theta_pitch_estimate = (pitch_estimate_acc * comp_alpha) + ((1 - comp_alpha)*(theta_pitch_estimate_prev + pitch_estimate_gyro));
            theta_pitch_estimate_prev = theta_pitch_estimate;


            printf("Roll:");
            printf("%.3f," , phi_roll_estimate * RAD_2_DEG);
            printf("Pitch:");
            printf("%.3f," , theta_pitch_estimate * RAD_2_DEG);
            printf("Yaw:");
            uint8_t dummy_data = 0;
            printf("%d" , dummy_data);
            printf("\n");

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