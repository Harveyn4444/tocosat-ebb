
#include "app_housekeeping.h"


SPACECRAFT_STATE app_housekeeping(void){

    // Periodically updates a counter
    if( (uint64_t)( msSinceBoot - previous_telemetry_update) >= housekeeping_telemetry_interval){

        //Read ADC Readings
        pico_internal_temperature = measure_pico_temperature();
        
        housekeeping_counter++;
        
        gpio_put(LED_PIN_2 , LED_2_state);    // Turns LED on
        
        // Toggles LED each Interval
        if(LED_2_state == 0){
            LED_2_state = 1;
        } else {
            LED_2_state = 0;
        }

        // Reading onboard local LM75
        main_onboard_temperature = LM75_ReadTemperature(i2c0, MAIN_LM75_ADDR);

        pcf8520_read_raw(i2c0 , MAIN_RTC_ADDR, raw_time);
        pcf8520_convert_time(real_time, raw_time);

        float bus_voltage = ina219_read_bus(INA219_I2C, POWER_INA219_ADDRESS);
        float shunt_voltage = ina219_read_shunt(INA219_I2C, POWER_INA219_ADDRESS); 
        float power = ina219_read_power(INA219_I2C, POWER_INA219_ADDRESS);
        float current = ina219_read_current(INA219_I2C, POWER_INA219_ADDRESS);

        float raw = ads1115_read(i2c1, POWER_ADS1115_ADDRESS, MUX_AIN0_GND);
        float volts = raw * (4.096f / 32768.0f); // 16 Bit conversion 4.096V gain
        float thermistor_temperaure = calculate_thermistor_temperature(volts);        


        mpu6050_read_raw(i2c0, SENS_MPU6050_ADDR, acceleration, gyro, &temp);

        // Applying Filter
        acceleration_f[0] = acceleration_f[0] - ( dlpf_alpha * (acceleration_f[0] - acceleration[0]));
        acceleration_f[1] = acceleration_f[1] - ( dlpf_alpha * (acceleration_f[1] - acceleration[1]));
        acceleration_f[2] = acceleration_f[2] - ( dlpf_alpha * (acceleration_f[2] - acceleration[2]));

        // mpu6050_read_acceleration(i2c0 , SENS_MPU6050_ADDR, acceleration);
        // mpu6050_read_gyro(i2c0, SENS_MPU6050_ADDR, gyro);


        process_gps_data(&gps_data);    // There should be data in the buffer filled up from the interrupt

        if (gps_data.is_valid){
            //printf("Latitude: %.6f\n", gps_data.latitude);
            // /printf("Longitude: %.6f\n", gps_data.longitude);
            gps_data.is_valid = false;
        }
  
        printf("\n");
       
        printf("%02d:%02d:%02d ", real_time[2], real_time[1], real_time[0]);
        printf("%02d/%02d/%02d ", real_time[3], real_time[5], real_time[6]);

        printf("HOUSEKEEPING %d | pico Temperature %.2f | onboard Temperature %.2f C \n" , housekeeping_counter , pico_internal_temperature , main_onboard_temperature);

        // printf(" %.6f , %.6f , %d \n" , gps_data.latitude , gps_data.longitude , gps_data.is_valid);

        // These are the raw numbers from the chip, so will need tweaking to be really useful.
        // See the datasheet for more information
        printf("Acc. X = %d, Y = %d, Z = %d\n", acceleration[0], acceleration[1], acceleration[2]);
        printf("Gyro. X = %d, Y = %d, Z = %d\n", gyro[0], gyro[1], gyro[2]);
        float gyroX = gyro[0] / 32.8f;    // te .0f means to divide as a float casts the other value to a float temorarliy
        printf("Gyro Rate X = %.3f deg/s \t" , gyroX);


        // // Temperature is simple so use the datasheet calculation to get deg C.
        // // Note this is chip temperature.
        // printf("Temp. = %f\n", (temp / 340.0) + 36.53);

        // mpu6050_read_acceleration(i2c0, SENS_MPU6050_ADDR, acceleration);
        // float accX = acceleration[0] / 16384.0f;    // te .0f means to divide as a float casts the other value to a float temorarliy
        float accX = acceleration_f[0] / 16384.0f;    // te .0f means to divide as a float casts the other value to a float temorarliy
        printf("Acc. X = %.3fg \n" , accX);

        printf("Bus Voltage: %0.2f V\n" , bus_voltage);
        printf("Shunt Voltage: %0.2f V\n" , shunt_voltage);
        printf("Power %0.2f mW\n" , power);
        printf("Current: %0.2f A\n" , current);

        printf("Thermistor Voltage: %.4f \n" , volts);
        printf("Thermistor Temperature: %.2f \n" , thermistor_temperaure);
        
        previous_telemetry_update = msSinceBoot;
    
        printf("\n");
        printf("|---------------------------------------------------------------|\n");
        
        //Sending a string
        // const char *msg = "TocoSat heartbeat\n";
		// 	int state = radio_transmit((uint8_t*)msg, strlen(msg));

        //Sending Raw Bytes
        uint8_t tx_data[] = {
            0xAA,
            0x55,
            0x01,
            0x02,
            0x03,
            0x04,
            0xFF
        };

        int state = radio_transmit(tx_data, sizeof(tx_data));
			
    }

    return HOUSEKEEPING;
}

float calculate_thermistor_temperature(float voltage){
    const float Vin = 3.3;
    const uint16_t R2 = 3000;
    const uint16_t R_0 = 3000;
    const uint16_t beta = 3892;

    // float thermistor_resistance = R2 * ((Vin / voltage) - 1);
    float thermistor_resistance = R2 * (voltage / (Vin - voltage));
    float thermistor_temperature = 1 / ( (1 / 298.15) + (1.0f / beta) *   log(thermistor_resistance / R_0) ); //Simpliied Steinhart-Hart eq - B parameter

    //return thermistor_temperature;//May need to change type as coulld return float
 // Convert Kelvin to Celsius
    return thermistor_temperature - 273.15f;
}