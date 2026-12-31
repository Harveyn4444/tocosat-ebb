#include "app_startup.h"



// Small helper functions to keep code tidy
void init_gps();
void init_lm75();
void init_gpio();
void init_rtc();
void init_ina219();
void init_ads1115();


SPACECRAFT_STATE app_startup(void){

    stdio_init_all();
    adc_init();

    sleep_ms(3000);  // Wait 3 seconds for USB serial to enumerate

    init_gpio();

	//Initialise I2C port at 400 kHz
    i2c_init(i2c0, 400 * 1000);
    i2c_init(i2c1, 400 * 1000);
    // Initialise I2C pins
    gpio_set_function(SDA0_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL0_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SDA1_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL1_PIN, GPIO_FUNC_I2C);

    // Initialising I2C interfaced Sensors
    init_rtc();
    init_lm75();
    init_ina219();
    init_ads1115();

    mpu6050_reset(i2c0 , SENS_MPU6050_ADDR);
    mpu6050_config_gyro(i2c0, SENS_MPU6050_ADDR, RATE_1000_DEG_S);

    radio_init();


    //Reading AccX config back
    const uint8_t ACCX_CONFIG_REGISTER = 0x1C; 
    uint8_t accx_config = 0;
    accx_config = mpu6050_read_register(i2c0, SENS_MPU6050_ADDR, ACCX_CONFIG_REGISTER);
    printf("Acc X: 0x%X \n" , accx_config);


    // Initialising the GPS UART - Parameters defined in config.h
    init_gps();

    printf("STARTUP \n");


    return IDLE;   //May return state
}


void init_gpio(){

    //Initilaising GPIO
    //LED_1 pin also assigned to ADC input channel 4.
	// gpio_init(LED_PIN_1);
    // gpio_set_dir(LED_PIN_1, GPIO_OUT);

    gpio_init(LED_PIN_2);
    gpio_set_dir(LED_PIN_2, GPIO_OUT);

    //gpio_put(LED_PIN_1 , 0);    // Turns LED off
    gpio_put(LED_PIN_2 , 0);    // Turns LED off

    LED_1_state = 0;
    LED_2_state = 0;

}

void init_rtc(){
    
    // Starting/resetting the RTC 
    // Currently does not enable battery 
    // pcf8520_reset();
    pcf8520_reset(i2c0 , MAIN_RTC_ADDR);

    // Only as a test 
    pcf820_write_current_time(i2c0 , MAIN_RTC_ADDR);    // Writes to a define struct inside the function

}

void init_lm75(){
    //Reading and reporting the LM75 default configuration
    // This will be moved to pico-lm75/lm75.c

    uint8_t REG_CONFIG = 0x01;
    uint8_t data[1] = {0};
    reg_read(i2c0, MAIN_LM75_ADDR, REG_CONFIG, data, 1);
    printf("Config register: 0x%02X\r\n", data[0]);

    
}



void init_gps(){

    uart_init(UART_ID, BAUD_RATE);

    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    uart_set_hw_flow(UART_ID, false, false);
    uart_set_format(UART_ID, 8, 1, UART_PARITY_NONE);
    uart_set_fifo_enabled(UART_ID, true);

        // And set up and enable the interrupt handlers
    irq_set_exclusive_handler(UART0_IRQ, on_uart_rx);   // on_uart_rx in nmea.c
    irq_set_enabled(UART0_IRQ, true);
    // Tell the UART peripheral to raise the RX interrupt (RX only, no TX)
    uart_set_irq_enables(UART_ID, true, false);


}

void init_ina219(){

    //Start Initial Talking to INA219
    ina219_config(INA219_I2C , POWER_INA219_ADDRESS);
    ina219_calibrate(INA219_I2C , POWER_INA219_ADDRESS);
    
} 

void init_ads1115(){
    ads1115_write_config(i2c1 , POWER_ADS1115_ADDRESS);
}