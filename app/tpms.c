#include "tpms.h"
#include "subghz_sdk.h"
#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int preferred_freq_mhz = 315; // default US market for Chevrolet Camaro 2017

int tpms_get_preferred_frequency(void) {
    return preferred_freq_mhz;
}

void tpms_set_preferred_frequency(int mhz) {
    if (mhz == 315 || mhz == 433) {
        preferred_freq_mhz = mhz;
    } else {
        printf("Fréquence non supportée: %d MHz. Valeurs acceptées: 315 ou 433\n", mhz);
    }
}

int tpms_detect_frequency(void) {
    // The vehicle target is typically 315 MHz on US-spec Camaro; allow override in UI.
    printf("(stub) Détection de fréquence: préférence actuelle %d MHz\n", preferred_freq_mhz);
    return preferred_freq_mhz;
}

const char *tpms_position_name(TpmsSensorPosition position) {
    static const char *names[TPMS_SENSOR_POS_COUNT] = {
        "Avant Gauche",
        "Avant Droite",
        "Arrière Gauche",
        "Arrière Droite"
    };

    if (position < 0 || position >= TPMS_SENSOR_POS_COUNT) {
        return "Inconnu";
    }
    return names[position];
}

void tpms_build_demo_record(uint8_t sensor_index, tpms_record_t *record) {
    if (record == NULL) {
        return;
    }

    memset(record, 0, sizeof(*record));
    record->position = (TpmsSensorPosition)(sensor_index % TPMS_SENSOR_POS_COUNT);
    record->learning_slot = (int)sensor_index;
    record->freq_mhz = preferred_freq_mhz;
    record->len = 8;
    record->raw[0] = 0xA5;
    record->raw[1] = 0x5A;
    record->raw[2] = (uint8_t)(0x20 + sensor_index);
    record->raw[3] = (uint8_t)(0x80 + (sensor_index * 11U));
    record->raw[4] = 0x00;
    record->raw[5] = 0x00;
    record->raw[6] = 0x00;
    record->raw[7] = (uint8_t)(0x10 + sensor_index);
}

void tpms_print_learning_guidance(void) {
    printf("Mode apprentissage RN / ECM:\n");
    printf("1. Mettre la voiture en mode apprentissage selon le manuel constructeur.\n");
    printf("2. Émettre les capteurs un par un, dans l'ordre du setup enregistré.\n");
    printf("3. Vérifier la validation du capteur sur le tableau de bord/appli.\n");
    printf("4. Sur le Flipper: appuyer sur le bouton principal pour passer au capteur suivant.\n");
}

int tpms_wait_for_next_packet_signal(void) {
    int confirm = -1;
    printf("Appuyer sur le bouton OK du Flipper pour envoyer le prochain paquet.\n");
    printf("Tapez 1 puis Entrée pour simuler ce bouton dans le debug console: ");
    if (scanf("%d", &confirm) != 1) {
        confirm = -1;
    }
    if (confirm != 1) {
        printf("Signal d'émission non confirmé, pas d'envoi.\n");
        return 0;
    }
    return 1;
}

void tpms_run_learning_sequence(int setup_id) {
    int count = storage_get_packet_count(setup_id);
    if (count <= 0) {
        printf("Aucun capteur dans ce setup.\n");
        return;
    }

    printf("Début de la séquence d'apprentissage sur %d capteurs.\n", count);
    for (int i = 0; i < count; ++i) {
        int position = storage_get_packet_position(setup_id, i);
        const uint8_t *packet = storage_get_packet_data(setup_id, i);
        int len = storage_get_packet_len(setup_id, i);
        int freq = storage_get_packet_frequency(setup_id, i);

        printf("Capteur %d/%d - position=%s - freq=%d MHz - prêt à être envoyé.\n",
               i + 1,
               count,
               tpms_position_name((TpmsSensorPosition)position),
               freq);

        if (!tpms_wait_for_next_packet_signal()) {
            printf("Séquence interrompue par l'utilisateur.\n");
            return;
        }

        tpms_emit_packet(packet, len);
        printf("Capteur %d envoyé.\n", i + 1);
    }

    printf("Séquence d'apprentissage terminée.\n");
}

void tpms_sniff_and_store(void) {
    static uint8_t sensor_counter = 0;
    tpms_record_t record;

    tpms_build_demo_record(sensor_counter, &record);
    printf("(stub) Sniffing TPMS sur %d MHz pour %s...\n",
           preferred_freq_mhz,
           tpms_position_name(record.position));
    printf("(stub) Paquet capturé (%u bytes), stockage dans le setup actif...\n", record.len);

    extern int storage_store_sensor(int position, const uint8_t *packet, int len, int freq_mhz);
    storage_store_sensor(record.position, record.raw, record.len, record.freq_mhz);

    sensor_counter++;
}

void tpms_emit_packet(const uint8_t *packet, int len) {
    #ifdef FURI
        SubGhzDevice* radio = NULL;
        uint32_t frequency_khz = (uint32_t)preferred_freq_mhz * 1000U;

        // The actual implementation must attach the Sub-GHz device and protocol that match
        // the vehicle and the TPMS format. This is the exact integration point for the real
        // Flipper firmware.
        subghz_tx_start(radio, frequency_khz, SUBGHZ_PROTOCOL_NONE);
        subghz_tx_send(radio, packet, (uint8_t)len, false);
        subghz_tx_stop(radio);
    #else
        (void)packet;
        printf("(stub) Emission de paquet de longueur %d sur %d MHz\n", len, preferred_freq_mhz);
    #endif
}
