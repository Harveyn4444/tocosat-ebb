#include "nmea.h"
#include "config.h"
#include <stdlib.h>

// Circular Buffer
#define BUFFER_SIZE 2048

uint8_t CircularBuffer[BUFFER_SIZE] = {0};
volatile uint16_t Head = 0;   // written only by ISR
volatile uint16_t Tail = 0;   // written only by main
bool isFull_Flag = false;

// RX interrupt handler
void on_uart_rx() {
    while (uart_is_readable(UART_ID)) {
        uint8_t byte_in = uart_getc(UART_ID);       // always read, this clears the interrupt

        uint16_t next = (Head + 1) % BUFFER_SIZE;
        if (next != Tail) {                          
            CircularBuffer[Head] = byte_in;
            Head = next;
        }
    }
}

// Read from Circular Buffer
static bool ReadFromBuffer(uint8_t *data) {
    if (Head == Tail) {
        return false;                                // empty
    }
    *data = CircularBuffer[Tail];
    Tail = (Tail + 1) % BUFFER_SIZE;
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
    static char line[MAX_NMEA_LENGTH];
    static int  len = 0;
    uint8_t c;

    while (ReadFromBuffer(&c)) {    // Replaces while true as only remians true whilst tere are bytes to be read
        if (c == 0){
            continue;   // Ignore 0 bytes
        }     
        if (c == '$'){
            len = 0;      // new sentence: restart le counter
        } 

        if (len >= MAX_NMEA_LENGTH - 2) {         // too long: start over
            len = 0;
            continue;
        }

        line[len++] = (char)c;  //satic so keeps state between calls - adds the read byte

        if (c == '\n') {    // If newline, means end of a NMEA string, add terminating byte afterwards to force parse of it
            line[len] = '\0';
            if (line[0] == '$') {       // If possible valid string // This could be stronger               
                parse_nmea_gps(line, gps_data); //Parse the buffer line and output the converted values to gps_data struct
            }
            len = 0;    // Reset buffer counter after a newline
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
    // if (strncmp(nmea_string, "$GPRMC", 6) != 0)
    // {
    //     return false;
    // }
    if (strncmp(nmea_string, "$GNRMC", 6) != 0)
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
    
    // removing prints for now
    //printf("Checksum Validation - String Length: %d\n", len);
    //printf("Full NMEA String: %s", nmea_string);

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

   // printf("Calculated Checksum: %s\n", hex_checksum);
    //printf("Received Checksum: %s\n", checksum_ptr + 1);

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