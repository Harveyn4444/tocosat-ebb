/*
    Working thourgh/with documentation from:
    https://ocw.cs.pub.ro/courses/eap/laboratoare/02

*/

#include <stdio.h>
#include <stdint.h>   //C99 allows for definitions like uint8_t

#include "inc/config.h"

#include "pico/stdlib.h"	//Default pico lib
#include <hardware/uart.h>
#include <hardware/irq.h>
#include "hardware/sync.h"

#define UART_INST uart0
#define UART0_TX 0
#define UART0_RX 1

uint64_t msSinceBoot = 0;
uint64_t prev_time = 0;
#define INTERVAL 1000

// Circular Buffer
#define BUFFER_SIZE 2048

//static volatile uint8_t  rx_buf[BUF_SIZE];
uint8_t CircularBuffer[BUFFER_SIZE] = {0};
static volatile uint16_t Head = 0;   // written only by ISR
static volatile uint16_t Tail = 0;   // written only by main
bool isFull_Flag = false;

uint32_t DroppedBytes = 0;
// RX interrupt handler
void on_uart_rx() {
    // Perform action based on the interrupt
    // Drain the FIFO. Reading the data is what clears the RX interrupt.
    
    while (uart_is_readable(UART_INST)) {
        uint8_t byte_in = uart_getc(UART_INST);

        if( isFull_Flag ){
            return;
        } else {
            CircularBuffer[Head] = byte_in;
            Head = (Head + 1) % BUFFER_SIZE;
            if(Head == Tail){
                isFull_Flag = 1;
            }
        }

    }
    
    // Clear the interrupt flag (important)
}

// Function to read data from a circular buffer
// static void print_and_clear_buffer(void) {
//     uint16_t stop = Head;            // snapshot
//     while (Tail != stop) {
//         putchar(CircularBuffer[Tail]);
//         Tail = (Tail + 1) & (BUFFER_SIZE - 1); // why - 1 ?
//     }
//     fflush(stdout);
// }
static bool ReadFromBuffer(uint8_t *data) {
    // Pause interrupts so the ISR can't touch Head/flag mid-read
    uint32_t irq_state = save_and_disable_interrupts();

    if (Head == Tail && !isFull_Flag) {
        restore_interrupts(irq_state);
        return false;                        // empty
    }
    *data = CircularBuffer[Tail];
    Tail = (Tail + 1) % BUFFER_SIZE;
    isFull_Flag = false;

    restore_interrupts(irq_state);
    return true;
}



int main(){
    stdio_init_all();
    msSinceBoot = to_ms_since_boot(get_absolute_time());
    
    // Init UART
    int baudrate = 9600;
    uart_init(UART_INST, baudrate);

    // Set the TX and RX pins by using the function select on the GPIO 0 and 1
    gpio_set_function(UART0_TX, GPIO_FUNC_UART);
    gpio_set_function(UART0_RX, GPIO_FUNC_UART);

    // Init IRQ and set/state the ISR for it
    // Set up a RX interrupt
    //int UART_IRQ = UART_ID == uart0 ? UART0_IRQ : UART1_IRQ;
    uart_set_format(UART_INST, 8, 1, UART_PARITY_NONE);
    uart_set_fifo_enabled(UART_INST, true);

    // And set up and enable the interrupt handlers
    irq_set_exclusive_handler(UART0_IRQ, on_uart_rx);
    irq_set_enabled(UART0_IRQ, true);
    
    // Tell the UART peripheral to raise the RX interrupt (RX only, no TX)
    uart_set_irq_enables(UART_INST, true, false);

    
    sleep_ms(3000);  // Wait 3 seconds for USB serial to enumerate
    printf("UART IRQ Example\n");

    while(1){
        msSinceBoot = to_ms_since_boot(get_absolute_time());
        if( (uint64_t)(msSinceBoot - prev_time) >= INTERVAL ){
            // read and print the circular buffer
            // print_and_clear_buffer();
            uint8_t c;
            while (ReadFromBuffer(&c)) {
                putchar(c);
            }
            fflush(stdout);

            prev_time - msSinceBoot;
        }    

    }
    return 0;
}