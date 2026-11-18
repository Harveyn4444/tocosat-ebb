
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

        mpu6050_read_raw(acceleration, gyro, &temp);



        printf("|---------------------------------------------------------------|\n");
        printf("%d \n" , housekeeping_counter);

        process_gps_data(&gps_data);    // There should be data in the buffer filled up from the interrupt

        if (gps_data.is_valid){
            //printf("Latitude: %.6f\n", gps_data.latitude);
            // /printf("Longitude: %.6f\n", gps_data.longitude);
            gps_data.is_valid = false;
        }
  
       
        printf("%02d:%02d:%02d ", real_time[2], real_time[1], real_time[0]);
        printf("%02d/%02d/%02d ", real_time[3], real_time[5], real_time[6]);

        printf("HOUSEKEEPING %d | pico Temperature %.2f | onboard Temperature %.2f C \n" , housekeeping_counter , pico_internal_temperature , main_onboard_temperature);

        printf(" %.6f , %.6f , %d \n" , gps_data.latitude , gps_data.longitude , gps_data.is_valid);

                // These are the raw numbers from the chip, so will need tweaking to be really useful.
        // See the datasheet for more information
        printf("Acc. X = %d, Y = %d, Z = %d\n", acceleration[0], acceleration[1], acceleration[2]);
        printf("Gyro. X = %d, Y = %d, Z = %d\n", gyro[0], gyro[1], gyro[2]);
        // Temperature is simple so use the datasheet calculation to get deg C.
        // Note this is chip temperature.
        printf("Temp. = %f\n", (temp / 340.0) + 36.53);
        
        previous_telemetry_update = msSinceBoot;
    
        printf("\n");
        printf("|---------------------------------------------------------------|\n");
        
    }

    return HOUSEKEEPING;
}