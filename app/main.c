// Flipper Zero TPMS Teacher - app flow prototype

#include <stdio.h>
#include <string.h>
#include "tpms.h"
#include "storage.h"

static void show_menu(void) {
    printf("\n=== Flipper TPMS Teacher ===\n");
    printf("1) Nouveau setup / enregistrer un capteur\n");
    printf("2) Sélectionner la fréquence (315 / 433)\n");
    printf("3) Lister les setups\n");
    printf("4) Voir un setup\n");
    printf("5) Émettre les capteurs d'un setup\n");
    printf("6) Aide apprentissage véhicule\n");
    printf("7) Simuler l'émission ordonnée (slot par slot)\n");
    printf("0) Quitter\n");
}

static int read_int_input(const char *prompt) {
    int value = 0;
    printf("%s", prompt);
    if (scanf("%d", &value) != 1) {
        value = -1;
    }
    return value;
}

static void print_positions(void) {
    printf("Positions supportées:\n");
    for (int i = 0; i < TPMS_SENSOR_POS_COUNT; ++i) {
        printf("  %d -> %s\n", i, tpms_position_name((TpmsSensorPosition)i));
    }
}

int main(void) {
    int choice = -1;
    storage_init();

    printf("Camaro 2017 V8 / TPMS paramétrage initial: fréquence par défaut %d MHz\n",
           tpms_get_preferred_frequency());
    print_positions();

    while (choice != 0) {
        show_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Entrée invalide. Sortie du menu.\n");
            break;
        }

        switch (choice) {
            case 1:
                tpms_sniff_and_store();
                break;
            case 2: {
                int freq = read_int_input("Fréquence cible (315 ou 433): ");
                tpms_set_preferred_frequency(freq);
                printf("Fréquence active: %d MHz\n", tpms_get_preferred_frequency());
                break;
            }
            case 3:
                storage_list_setups();
                break;
            case 4: {
                int id = read_int_input("ID du setup à afficher: ");
                storage_show_setup(id);
                break;
            }
            case 5: {
                int id = read_int_input("ID du setup à émettre: ");
                storage_emit_setup(id);
                break;
            }
            case 6:
                tpms_print_learning_guidance();
                break;
            case 7: {
                int setup_id = read_int_input("ID du setup à émettre pas-à-pas: ");
                tpms_run_learning_sequence(setup_id);
                break;
            }
            case 0:
                break;
            default:
                printf("Choix inconnu\n");
                break;
        }
    }

    storage_shutdown();
    printf("Au revoir\n");
    return 0;
}
