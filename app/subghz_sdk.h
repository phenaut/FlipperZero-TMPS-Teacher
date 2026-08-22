#ifndef SUBGHZ_SDK_H
#define SUBGHZ_SDK_H

#include <stdint.h>
#include <stdbool.h>

#ifdef FURI
#include <furi.h>
#include <subghz/subghz.h>

// Real Flipper SDK API surfaces used by this app.
// The exact types may differ slightly by firmware branch, but these are the points we target.
void subghz_tx_start(SubGhzDevice* device, uint32_t frequency_khz, SubGhzProtocol protocol);
void subghz_tx_stop(SubGhzDevice* device);
bool subghz_tx_send(SubGhzDevice* device, const uint8_t* data, uint8_t len, bool repeat);

void subghz_rx_start(SubGhzDevice* device, uint32_t frequency_khz);
void subghz_rx_stop(SubGhzDevice* device);
bool subghz_rx_get_packet(SubGhzDevice* device, uint8_t* out_data, uint8_t* out_len, uint32_t* out_frequency_khz);

#else
// SDK-neutral placeholders for host builds. Replace by the real Flipper SDK APIs when
// integrating the application into the firmware tree.
typedef struct SubGhzDevice { int dummy; } SubGhzDevice;
typedef struct SubGhzReceiver { int dummy; } SubGhzReceiver;
typedef struct SubGhzTransmitter { int dummy; } SubGhzTransmitter;
typedef enum SubGhzProtocol { SUBGHZ_PROTOCOL_NONE = 0 } SubGhzProtocol;

static inline void subghz_tx_start(SubGhzDevice* device, uint32_t frequency_khz, SubGhzProtocol protocol) {
    (void)device; (void)frequency_khz; (void)protocol;
}
static inline void subghz_tx_stop(SubGhzDevice* device) { (void)device; }
static inline bool subghz_tx_send(SubGhzDevice* device, const uint8_t* data, uint8_t len, bool repeat) {
    (void)device; (void)data; (void)len; (void)repeat; return true;
}
static inline void subghz_rx_start(SubGhzDevice* device, uint32_t frequency_khz) { (void)device; (void)frequency_khz; }
static inline void subghz_rx_stop(SubGhzDevice* device) { (void)device; }
static inline bool subghz_rx_get_packet(SubGhzDevice* device, uint8_t* out_data, uint8_t* out_len, uint32_t* out_frequency_khz) {
    (void)device; (void)out_data; (void)out_len; (void)out_frequency_khz; return false;
}
#endif

#endif // SUBGHZ_SDK_H
