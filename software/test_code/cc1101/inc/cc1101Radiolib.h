#ifndef _CC1101_RADIOLIB_H
#define _CC1101_RADIOLIB_H

#include <stdint.h>
#include <stddef.h>

#define RADIO_ERR_NONE 0

#ifdef __cplusplus
extern "C" {
#endif


// Code goes here
void radio_init(void);

int radio_transmit(uint8_t *data, uint8_t len);

// Blocks until a packet arrives or an error occurs.
// Fills buffer (up to buffer_size bytes) and null-terminates it.
// Returns RADIO_ERR_NONE (0) on success, or a negative error code.
int radio_receive(uint8_t *buffer, size_t buffer_size);


#ifdef __cplusplus
}
#endif


#endif