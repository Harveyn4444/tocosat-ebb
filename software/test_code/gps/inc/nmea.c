#include "nmea.h"
#include "config.h"


// Circular Buffer
#define BUFFER_SIZE 2048

uint8_t CircularBuffer[BUFFER_SIZE] = {0};
volatile uint16_t Head = 0;   // written only by ISR
volatile uint16_t Tail = 0;   // written only by main
bool isFull_Flag = false;

// RX interrupt handler
void on_uart_rx() {
    // Perform action based on the interrupt
    // Drain the FIFO. Reading the data is what clears the RX interrupt.
    
    while (uart_is_readable(UART_ID)) {
        uint8_t byte_in = uart_getc(UART_ID);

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







/**
 * @brief Processes incoming GPS data from the UART interface.
 *
 * This function reads NMEA sentences from the UART interface, validates them,
 * and updates the GPSData structure if a valid sentence is received.
 *
 * @param gps_data Pointer to the GPSData structure to store the parsed data.
 */
void process_gps_data(GPSData *gps_data)
{
    char nmea_buffer[MAX_NMEA_LENGTH];
    int chars_read = 0;

    while (true)
    {
        // string too long
        if (chars_read >= MAX_NMEA_LENGTH - 1)
            break;
        char received_char = uart_getc(UART_ID);
        // ignore zero bytes
        if (received_char == 0) {
            continue;
        }
        nmea_buffer[chars_read] = received_char;

        // NMEA strings are terminated by a newline character
        if ((int)received_char == 10)
        {
            nmea_buffer[chars_read + 1] = '\0';

            if (parse_nmea_gps(nmea_buffer, gps_data))
            {
                printf("Valid GPS Data Received\n");
            }
            break;
        }
        else
        {
            chars_read++;
        }
    }
}



/**
 * @brief Parses an NMEA sentence and extracts GPS data.
 *
 * This function parses an NMEA sentence (currently only $GPRMC) and extracts
 * latitude, longitude, and validity information. It also validates the checksum.
 *
 * @param nmea_string The NMEA sentence to parse.
 * @param gps_data Pointer to the GPSData structure to store the parsed data.
 * @return true if the sentence was successfully parsed, false otherwise.
 */
bool parse_nmea_gps(char *nmea_string, GPSData *gps_data)
{
    if (!validate_nmea_checksum(nmea_string))
    {
        printf("Invalid NMEA Checksum\n");
        return false;
    }

    // Ignore all NMEA strings that are not of type GPRMC
    if (strncmp(nmea_string, "$GPRMC", 6) != 0)
    {
        return false;
    }
    
    char *token;
    char *tokens[12] = {0};
    int token_count = 0;

    // Tokenize the string
    token = strtok(nmea_string, ",");
    while (token != NULL && token_count < 12)
    {
        tokens[token_count++] = token;

        token = strtok(NULL, ",");
    }

    // Check if we have enough tokens and data is valid
    if (token_count >= 7 && strcmp(tokens[2], "A") == 0)
    {
        if (strlen(tokens[3]) > 0)
        {
            convert_nmea_to_decimal(tokens[3], &gps_data->latitude);
            if (tokens[4][0] == 'S')
                gps_data->latitude = -gps_data->latitude;
        }

        if (strlen(tokens[5]) > 0)
        {
            convert_nmea_to_decimal(tokens[5], &gps_data->longitude);
            if (tokens[6][0] == 'W')
                gps_data->longitude = -gps_data->longitude;
        }

        gps_data->is_valid = true;
        return true;
    }
    return false;
}


/**
 * @brief Validates the checksum of an NMEA sentence.
 *
 * This function calculates the checksum of the NMEA sentence and compares it
 * with the checksum provided in the sentence. If they match, the sentence is valid.
 *
 * @param nmea_string The NMEA sentence to validate.
 * @return true if the checksum is valid, false otherwise.
 */
bool validate_nmea_checksum(char *nmea_string)
{
    int len = strlen(nmea_string);
    printf("Checksum Validation - String Length: %d\n", len);
    printf("Full NMEA String: %s", nmea_string);

    if (len < 7)
    {
        printf("Invalid: Too short (< 7 chars)\n");
        return false;
    }

    char *checksum_ptr = strchr(nmea_string, '*');
    if (!checksum_ptr)
    {
        printf("Invalid: No checksum marker (*) found\n");
        return false;
    }

    uint8_t calculated_checksum = 0;
    for (char *p = nmea_string + 1; p < checksum_ptr; p++)
    {
        calculated_checksum ^= *p;
    }

    char hex_checksum[3];
    snprintf(hex_checksum, sizeof(hex_checksum), "%02X", calculated_checksum);

    printf("Calculated Checksum: %s\n", hex_checksum);
    printf("Received Checksum: %s\n", checksum_ptr + 1);

    bool is_valid = strncmp(hex_checksum, checksum_ptr + 1, 2) == 0;
    if (!is_valid) {
        printf("Checksum Validation: INVALID\n");
    }
    return is_valid;
}


/**
 * @brief Converts an NMEA coordinate to decimal degrees.
 *
 * This function converts an NMEA-formatted coordinate (DDMM.MMMM) to
 * decimal degrees (DD.DDDDDD).
 *
 * @param nmea_coord The NMEA coordinate string to convert.
 * @param decimal_coord Pointer to store the converted decimal coordinate.
 */
void convert_nmea_to_decimal(char *nmea_coord, float *decimal_coord)
{
    float degrees = atof(nmea_coord) / 100.0;
    int int_degrees = (int)degrees;
    float minutes = (degrees - int_degrees) * 100.0;

    *decimal_coord = int_degrees + (minutes / 60.0);
}