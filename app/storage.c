#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Simple in-memory storage for the app skeleton. Replace with persistent flash storage
// when integrating into the Flipper Zero SDK.

#define MAX_SETUPS 16
#define MAX_PACKETS_PER_SETUP 8

struct packet_entry {
    uint8_t data[64];
    int len;
    int freq_mhz;
    int wheel_position;
};

struct setup_entry {
    int id;
    int packet_count;
    struct packet_entry packets[MAX_PACKETS_PER_SETUP];
};

static struct setup_entry setups[MAX_SETUPS];
static int setups_used = 0;
static int active_setup_index = -1;

void storage_init(void) {
    for (int i = 0; i < MAX_SETUPS; ++i) {
        setups[i].id = -1;
        setups[i].packet_count = 0;
    }
    setups_used = 0;
    active_setup_index = -1;
    printf("(stub) Storage initialisé (mémoire)\n");
}

void storage_shutdown(void) {
    printf("(stub) Storage arrêté\n");
}

int storage_create_setup(void) {
    if (setups_used >= MAX_SETUPS) {
        printf("Erreur: nombre maximum de setups atteint\n");
        return -1;
    }

    int id = setups_used;
    setups[setups_used].id = id;
    setups[setups_used].packet_count = 0;
    setups_used++;
    active_setup_index = setups_used - 1;
    printf("Création d'un nouveau setup id=%d\n", id);
    return id;
}

int storage_set_active_setup(int id) {
    if (id < 0 || id >= setups_used) {
        printf("Setup introuvable pour activation\n");
        return -1;
    }
    active_setup_index = id;
    printf("Setup actif = %d\n", id);
    return id;
}

int storage_store_sensor(int position, const uint8_t *packet, int len, int freq_mhz) {
    if (position < 0 || position >= MAX_PACKETS_PER_SETUP) {
        printf("Position invalide pour le capteur: %d\n", position);
        return -1;
    }

    if (setups_used == 0 || active_setup_index < 0) {
        if (storage_create_setup() < 0) {
            return -1;
        }
    }

    struct setup_entry *s = &setups[active_setup_index];
    if (s->packet_count >= MAX_PACKETS_PER_SETUP) {
        printf("Le setup actif est plein; création d'un nouveau setup.\n");
        if (storage_create_setup() < 0) {
            return -1;
        }
        s = &setups[active_setup_index];
    }

    int idx = s->packet_count;
    if (len > (int)sizeof(s->packets[idx].data)) {
        len = sizeof(s->packets[idx].data);
    }

    memcpy(s->packets[idx].data, packet, (size_t)len);
    s->packets[idx].len = len;
    s->packets[idx].freq_mhz = freq_mhz;
    s->packets[idx].wheel_position = position;
    s->packet_count++;

    printf("Capteur stocké dans setup %d, position=%d, len=%d, freq=%d MHz\n",
           s->id, position, len, freq_mhz);
    return s->id;
}

int storage_store_packet(const uint8_t *packet, int len, int freq_mhz) {
    return storage_store_sensor(0, packet, len, freq_mhz);
}

void storage_list_setups(void) {
    printf("Setups enregistrés: %d\n", setups_used);
    for (int i = 0; i < setups_used; ++i) {
        printf("- ID %d: %d paquets%s\n",
               setups[i].id,
               setups[i].packet_count,
               i == active_setup_index ? " (actif)" : "");
    }
}

void storage_show_setup(int id) {
    if (id < 0 || id >= setups_used) {
        printf("Setup introuvable\n");
        return;
    }

    struct setup_entry *s = &setups[id];
    printf("Détails setup %d: %d paquets\n", s->id, s->packet_count);
    for (int i = 0; i < s->packet_count; ++i) {
        static const char *wheel_names[] = {
            "Avant Gauche",
            "Avant Droite",
            "Arrière Gauche",
            "Arrière Droite"
        };
        int pos = s->packets[i].wheel_position;
        const char *name = (pos >= 0 && pos < 4) ? wheel_names[pos] : "Inconnu";
        printf("  Packet %d: position=%s len=%d freq=%d MHz\n",
               i,
               name,
               s->packets[i].len,
               s->packets[i].freq_mhz);
    }
}

void storage_emit_setup(int id) {
    if (id < 0 || id >= setups_used) {
        printf("Setup introuvable\n");
        return;
    }

    struct setup_entry *s = &setups[id];
    printf("Emission des %d paquets du setup %d\n", s->packet_count, s->id);
    for (int i = 0; i < s->packet_count; ++i) {
        extern void tpms_emit_packet(const uint8_t *packet, int len);
        printf("Emission du capteur %d (%s)\n",
               i,
               (s->packets[i].wheel_position >= 0 && s->packets[i].wheel_position < 4)
                   ? ((s->packets[i].wheel_position == 0) ? "Avant Gauche" :
                      (s->packets[i].wheel_position == 1) ? "Avant Droite" :
                      (s->packets[i].wheel_position == 2) ? "Arrière Gauche" : "Arrière Droite")
                   : "Inconnu");
        tpms_emit_packet(s->packets[i].data, s->packets[i].len);
    }
}

void storage_emit_setup_stepwise(int id) {
    if (id < 0 || id >= setups_used) {
        printf("Setup introuvable\n");
        return;
    }

    struct setup_entry *s = &setups[id];
    printf("Mode émission pas-à-pas. Appuyez sur le bouton du Flipper pour envoyer le prochain paquet.\n");

    for (int i = 0; i < s->packet_count; ++i) {
        printf("Capteur %d/%d - position=%s - prêt pour l'envoi.\n",
               i + 1,
               s->packet_count,
               (s->packets[i].wheel_position >= 0 && s->packets[i].wheel_position < 4)
                   ? ((s->packets[i].wheel_position == 0) ? "Avant Gauche" :
                      (s->packets[i].wheel_position == 1) ? "Avant Droite" :
                      (s->packets[i].wheel_position == 2) ? "Arrière Gauche" : "Arrière Droite")
                   : "Inconnu");
        extern int tpms_wait_for_next_packet_signal(void);
        int ok = tpms_wait_for_next_packet_signal();
        if (ok) {
            extern void tpms_emit_packet(const uint8_t *packet, int len);
            tpms_emit_packet(s->packets[i].data, s->packets[i].len);
            printf("Paquet %d envoyé.\n", i + 1);
        } else {
            printf("Annulation / attente: paquet %d non envoyé.\n", i + 1);
            break;
        }
    }
}

int storage_get_setup_count(void) {
    return setups_used;
}

int storage_get_setup_id_by_index(int index) {
    if (index < 0 || index >= setups_used) {
        return -1;
    }
    return setups[index].id;
}

int storage_get_packet_count(int setup_id) {
    if (setup_id < 0 || setup_id >= setups_used) {
        return -1;
    }
    return setups[setup_id].packet_count;
}

const uint8_t *storage_get_packet_data(int setup_id, int packet_index) {
    if (setup_id < 0 || setup_id >= setups_used) {
        return NULL;
    }
    if (packet_index < 0 || packet_index >= setups[setup_id].packet_count) {
        return NULL;
    }
    return setups[setup_id].packets[packet_index].data;
}

int storage_get_packet_len(int setup_id, int packet_index) {
    if (setup_id < 0 || setup_id >= setups_used) {
        return -1;
    }
    if (packet_index < 0 || packet_index >= setups[setup_id].packet_count) {
        return -1;
    }
    return setups[setup_id].packets[packet_index].len;
}

int storage_get_packet_frequency(int setup_id, int packet_index) {
    if (setup_id < 0 || setup_id >= setups_used) {
        return -1;
    }
    if (packet_index < 0 || packet_index >= setups[setup_id].packet_count) {
        return -1;
    }
    return setups[setup_id].packets[packet_index].freq_mhz;
}

int storage_get_packet_position(int setup_id, int packet_index) {
    if (setup_id < 0 || setup_id >= setups_used) {
        return -1;
    }
    if (packet_index < 0 || packet_index >= setups[setup_id].packet_count) {
        return -1;
    }
    return setups[setup_id].packets[packet_index].wheel_position;
}
