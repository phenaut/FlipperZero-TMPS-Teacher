// tpms_app.c
// Flipper TPMS Teacher - SDK integration wrapper

// This file attempts to provide a safe integration point for the Flipper Zero SDK.
// When compiled inside the SDK (FURI defined), it uses SDK headers to register
// a simple application entry. Otherwise it falls back to the console main() in main.c.

#ifdef FURI
#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>
#include <subghz/subghz.h>
#include "tpms.h"
#include "storage.h"

#define TPMS_APP_SETUP_ID 0

typedef struct {
    int setup_id;
    int packet_index;
    int packet_count;
    bool running;
} TpmsAppState;

static void tpms_app_update_display(Gui* gui, TpmsAppState* state) {
    // Placeholder: in a real firmware app, update a label or view with the current wheel and packet index.
    UNUSED(gui);
    if (state->setup_id < 0 || state->packet_count <= 0) {
        FURI_LOG_I("tpms", "No setup loaded");
        return;
    }

    int position = storage_get_packet_position(state->setup_id, state->packet_index);
    int freq = storage_get_packet_frequency(state->setup_id, state->packet_index);
    int len = storage_get_packet_len(state->setup_id, state->packet_index);
    FURI_LOG_I(
        "tpms",
        "Packet %d/%d | pos=%d | freq=%dMHz | len=%d",
        state->packet_index + 1,
        state->packet_count,
        position,
        freq,
        len);
}

static bool tpms_app_handle_event(TpmsAppState* state, InputEvent* event) {
    if (event == NULL) {
        return true;
    }

    if (event->type == InputTypePress && event->key == InputKeyOk) {
        if (state->packet_index >= state->packet_count) {
            state->running = false;
            return false;
        }

        const uint8_t* packet = storage_get_packet_data(state->setup_id, state->packet_index);
        int len = storage_get_packet_len(state->setup_id, state->packet_index);
        if (packet != NULL && len > 0) {
            tpms_emit_packet(packet, len);
            state->packet_index += 1;
            tpms_app_update_display(NULL, state);
            if (state->packet_index >= state->packet_count) {
                state->running = false;
            }
        }
        return true;
    }

    if (event->type == InputTypePress && event->key == InputKeyBack) {
        state->running = false;
        return false;
    }

    return true;
}

static void tpms_app_ui_task(void* ctx) {
    FuriMessageQueue* event_queue = furi_message_queue_alloc(8, sizeof(InputEvent));
    Gui* gui = furi_record_open(RECORD_GUI);
    TpmsAppState state = {
        .setup_id = TPMS_APP_SETUP_ID,
        .packet_index = 0,
        .packet_count = storage_get_packet_count(TPMS_APP_SETUP_ID),
        .running = true,
    };

    // In a real firmware app, the view would display packet info and state.
    // This stub keeps the logic: button press => send next packet.
    while(state.running) {
        InputEvent event;
        if(furi_message_queue_get(event_queue, &event, 100) == FuriStatusOk) {
            if (!tpms_app_handle_event(&state, &event)) {
                break;
            }
        }
    }

    furi_record_close(RECORD_GUI);
    furi_message_queue_free(event_queue);
    (void)gui;
}

int32_t tpms_app(void* p) {
    UNUSED(p);
    storage_init();
    tpms_detect_frequency();

    // Demo setup used to show the packet-by-packet transmission workflow.
    // The real app would load the saved setup from flash first.
    tpms_record_t record;
    for (int i = 0; i < TPMS_SENSOR_POS_COUNT; ++i) {
        tpms_build_demo_record((uint8_t)i, &record);
        storage_store_sensor(record.position, record.raw, record.len, record.freq_mhz);
    }

    tpms_app_ui_task(NULL);
    storage_shutdown();
    return 0;
}

#else // FURI not defined
// When building outside the SDK, do nothing here. The console main() in main.c is used.
#endif // FURI
