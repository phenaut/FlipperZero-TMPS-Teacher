#ifndef TPMS_H
#define TPMS_H

#include <stdint.h>

typedef enum {
    TPMS_SENSOR_POS_FRONT_LEFT = 0,
    TPMS_SENSOR_POS_FRONT_RIGHT,
    TPMS_SENSOR_POS_REAR_LEFT,
    TPMS_SENSOR_POS_REAR_RIGHT,
    TPMS_SENSOR_POS_COUNT
} TpmsSensorPosition;

typedef struct {
    uint8_t raw[64];
    uint8_t len;
    int freq_mhz;
    TpmsSensorPosition position;
    int learning_slot;
} tpms_record_t;

// Preferred frequency in MHz (315 or 433)
int tpms_get_preferred_frequency(void);
void tpms_set_preferred_frequency(int mhz);

// Start sniffing/recording a single sensor and store it
void tpms_sniff_and_store(void);

// Emit a recorded packet (raw) on the configured frequency
// packet: pointer to bytes, len: length in bytes
void tpms_emit_packet(const uint8_t *packet, int len);

// Try to detect best frequency (stub)
int tpms_detect_frequency(void);

// Convenience helper for vehicle learning procedure
void tpms_print_learning_guidance(void);

// User interaction helper: wait for the physical "next packet" button on Flipper.
// Returns 1 when the user confirms, 0 otherwise.
int tpms_wait_for_next_packet_signal(void);

// Run the relearn sequence for one setup, packet-by-packet, waiting for an explicit user
// confirmation before each emission.
void tpms_run_learning_sequence(int setup_id);

// Helper to build a demo TPMS packet with a sensor position
void tpms_build_demo_record(uint8_t sensor_index, tpms_record_t *record);

// Position label for UI display
const char *tpms_position_name(TpmsSensorPosition position);

#endif // TPMS_H
