#ifndef STORAGE_H
#define STORAGE_H

#include <stdint.h>

void storage_init(void);
void storage_shutdown(void);

// Create or reuse the active setup.
int storage_create_setup(void);

// Store a sensor packet for a specific wheel position in the active setup.
int storage_store_sensor(int position, const uint8_t *packet, int len, int freq_mhz);

// Store a raw packet as part of the current/new setup.
int storage_store_packet(const uint8_t *packet, int len, int freq_mhz);

// List saved setups (simple console output for skeleton).
void storage_list_setups(void);

// Show details of a specific setup (by numeric id).
void storage_show_setup(int id);

// Emit all packets in a setup (by id).
void storage_emit_setup(int id);

// Emit packets one by one; the user presses a physical button to advance to the next packet.
void storage_emit_setup_stepwise(int id);

// Set the active setup that will receive new sensor capture(s).
int storage_set_active_setup(int id);

// Return number of saved setups.
int storage_get_setup_count(void);

// Return setup id at index.
int storage_get_setup_id_by_index(int index);

// Return the number of packets in a setup.
int storage_get_packet_count(int setup_id);

// Access a packet by setup id and packet index.
const uint8_t *storage_get_packet_data(int setup_id, int packet_index);
int storage_get_packet_len(int setup_id, int packet_index);
int storage_get_packet_frequency(int setup_id, int packet_index);
int storage_get_packet_position(int setup_id, int packet_index);

#endif // STORAGE_H
