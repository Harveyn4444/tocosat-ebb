#include "cc1101Radiolib.h"

//#include <RadioLib.h>
#include "hal/RPiPico/PicoHal.h"

// H/W setup for the TocoSat EBB Board
// ---- SPI pins ----
#define SPI_PORT spi0
#define SPI_MISO 4
#define SPI_MOSI 7
#define SPI_SCK  6
// #define SPI_MISO 4
// #define SPI_MOSI 3
// #define SPI_SCK  2

// ---- CC1101 pins ----
#define RADIO_CS   5
#define RADIO_GDO0 3
#define RADIO_RST  RADIOLIB_NC
#define RADIO_GDO2 2

// #define RADIO_CS   5
// #define RADIO_GDO0 6
// #define RADIO_RST  RADIOLIB_NC
// #define RADIO_GDO2 7

// ---- radio settings: MUST match on both TX and RX boards ----
#define RADIO_FREQ_MHZ      433.92
#define RADIO_BITRATE_KBPS  9.6
#define RADIO_FREQDEV_KHZ  19.2
#define RADIO_RXBW_KHZ      100.0
#define RADIO_TXPOWER_DBM   2
#define RADIO_PREAMBLE_BITS 32

static PicoHal* hal = new PicoHal(SPI_PORT, SPI_MISO, SPI_MOSI, SPI_SCK);
static CC1101 radio = new Module(hal, RADIO_CS, RADIO_GDO0, RADIO_RST, RADIO_GDO2);

extern "C" void radio_init(void) {
    printf("[CC1101] Initializing ... ");
    ConfigFSK_t config;
    int state = radio.begin(config);
    if (state != RADIOLIB_ERR_NONE) {
        printf("failed, code %d\n", state);
        return;
    }
    printf("success!\n");

    radio.setNodeAddress(0x01, 1);
}

extern "C" int radio_transmit(uint8_t *data, uint8_t len) {
    return radio.transmit(data, len);
}

extern "C" int radio_receive(uint8_t *buffer, size_t buffer_size) {
    size_t length = buffer_size;
    int state = radio.receive(buffer, length);

    if (state == RADIOLIB_ERR_NONE) {
        if (length < buffer_size) buffer[length] = '\0';
        else buffer[buffer_size - 1] = '\0';

        printf("[CC1101] Data:\t\t%s\n", buffer);
        printf("[CC1101] RSSI:\t\t%.2f dBm\n", radio.getRSSI());
        printf("[CC1101] LQI:\t\t%d\n\n", radio.getLQI());
    } else if (state == RADIOLIB_ERR_CRC_MISMATCH) {
        printf("[CC1101] CRC error!\n");
    } else {
        printf("[CC1101] receive failed, code %d\n", state);
    }

    return state;
}