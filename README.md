# FlipperZero-TMPS-Teacher
Ecouter les paramètres TPMS de chaque roue, une par une, puis les réémettre lorsque la voiture est en apprentissage.

Actuellement :
- squelette de l'application Flipper dans [app/](/home/pierre/Documents/Git/FlipperZero-TMPS-Teacher/app)
- support conceptuel de fréquence 315/433 MHz
- stockage en mémoire de setups ordonnés pour l'enregistrement et la lecture de capteurs
- procédure d'apprentissage affichée dans le menu

Remarque de conception : pour une Chevrolet Camaro 2017, le cœur de la cible est le marché US avec fréquence 315 MHz, avec 433 MHz en option selon le pays et le module installé.
