Analyse rapide du protocole TPMS attendu

- Pour une Chevrolet Camaro 2017, l'usage courant sur le marché US est la fréquence 315 MHz.
- Les capteurs TPMS commerciaux utilisent souvent des messages de type periodic wake-up + report, puis un mode d'apprentissage ou de relearning côté véhicule.
- Le Flipper Zero ne peut pas simplement "copier" le capteur sans connaître le format de trame exact. L'application doit donc :
  1. capturer un paquet brut ;
  2. décoder l'identifiant de capteur et le type de message ;
  3. stocker le paquet dans un setup ordonné ;
  4. ré-émettre ce paquet sur la bonne fréquence pendant le mode apprentissage du véhicule.

Recommandation technique

- Implémentation cible : sous-GHz RX/TX sur 315 MHz, avec fallback 433 MHz par menu.
- Stocker le paquet brut et sa fréquence dans un setup unique ; chaque capteur a son ordre de positionnement (avant gauche, avant droite, arrière gauche, arrière droite).
- Ne pas considérer le mode "apprentissage voiture" comme un test de sécurité. Le véhicule doit être préparé par l'utilisateur selon le manuel fabricant.

Ce document sert de base de conception pour l'application, avant la vraie intégration dans le SDK Flipper.
