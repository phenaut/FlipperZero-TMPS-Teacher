Flipper TPMS Teacher - skeleton

But: ceci est un squelette initial destiné à guider le développement et l'intégration dans le SDK Flipper Zero.

Objectif

- Enregistrer les capteurs TPMS (un par un), stocker des "setups" et rejouer (émettre) les paquets pour les apprendre au véhicule (Camaro 2017).

Etat actuel

- Fichiers de base créés : main.c, tpms.c/h, storage.c/h
- Ils contiennent des stubs et une interface console simple pour tests hors SDK.

Prochaines étapes pour une intégration complète

1) Intégrer l'app dans le Flipper Zero SDK : remplacer les printf/scanf par l'UI et événements du SDK.
2) Implémenter la capture Sub-GHz RX en utilisant les APIs du SDK (sniffing, buffers, démodulation si nécessaire). Le module de compatibilité [subghz_sdk.h](/home/pierre/Documents/Git/FlipperZero-TMPS-Teacher/app/subghz_sdk.h) fournit un point d'entrée SDK-neutral pour la future intégration.
3) Implémenter l'émission Sub-GHz TX correcte (format, modulation, puissance) avec prudence réglementaire.
4) Remplacer le stockage en mémoire par un stockage persistant (fichiers sur flash) et migration JSON/binaire.
5) Ajouter la sélection de fréquence 315/433 MHz dans l'UI et la détection automatique en option.
6) Tests sur véhicule en suivant la procédure d'apprentissage fournisseur (mettre le véhicule en mode apprentissage avant émission).

Implémentation actuelle

- Le squelette supporte maintenant des positions de roue nommées (avant gauche, avant droite, arrière gauche, arrière droite).
- Le code de capture crée un paquet de démonstration structuré avec index de capteur et fréquence active.
- Le module est prêt pour l'intégration réelle de la radio Sub-GHz dans le firmware Flipper.
- Le mode d'émission est désormais conçu pour être un envoi pas-à-pas : l'utilisateur appuie sur le bouton du Flipper pour valider l'envoi du capteur suivant vers le récepteur de la voiture.

Sécurité et conformité

- L'utilisateur doit s'assurer qu'il a le droit d'émettre sur la fréquence choisie et doit déclencher le mode apprentissage du véhicule avant l'émission.
- Cette application peut être utilisée uniquement avec un véhicule dont l'utilisateur possède la clé/autorisation.

Contact

- Commencer l'intégration et je peux :
  - Adapter le code au framework Flipper SDK (UI, file APIs, Sub-GHz APIs).
  - Implémenter la détection automatique de fréquence et le format d'enregistrement.

Intégration SDK (étapes immédiates)

- Un wrapper d'intégration a été ajouté: [tpms_app.c](/home/pierre/Documents/Git/FlipperZero-TMPS-Teacher-1/app/tpms_app.c). Il tente d'utiliser les headers du SDK quand FURI est défini, et retombe sur le squelette console sinon.
- Un CMake template a été ajouté: [CMakeLists.txt](/home/pierre/Documents/Git/FlipperZero-TMPS-Teacher-1/app/CMakeLists.txt). Adapter la ligne de linkage à la configuration du firmware (libfuri, gui, subghz).

Prochaines tâches pour compléter l'intégration

1) Remplacer les stubs dans tpms.c par des appels réels au module Sub-GHz du SDK (rx/tx). Voir les fonctions et buffers fournis par libsubghz.
2) Remplacer le stockage mémoire par l'API fichier du SDK (furi_record_open / file APIs) pour persistance sur flash.
3) Remplacer printf/scanf UI par GUI views et navigation (View/Gui labels, menus, input handling).
4) Tester la compilation dans l'environnement firmware et ajuster CMakeLists pour lier les bibliothèques correctes.

Notes de prudence

- Lors de l'implémentation du TX Sub-GHz, respecter les règles locales d'émission et n'émettre qu'en présence d'une procédure d'apprentissage activée sur le véhicule.

