# Séance 06 – Pablo ONILLON--VALENCIA – 04/12/2026 (après-midi)

## 🎯 Objectifs de la séance

- Monter la roue arrière sur le moteur
- Trouver une solution pour monter la seconde roue arrière malgré le moteur défectueux

### Bilan des objectifs

| Objectif | Résultat |
|---|---|
| Monter la roue arrière sur le moteur | ✅ Roue arrière droite montée |
| Solution pour la seconde roue arrière | ⚠️ Pièce de remplacement conçue et impression lancée, pièces pas encore récupérées |

## 🔧 Travail réalisé

### 1. Montage de la roue arrière droite

La roue arrière droite est entraînée par le moteur. La liaison se fait par un coupleur hexagonal, pièce intermédiaire entre l'arbre du moteur et la roue :
1. fixation du coupleur sur l'arbre du moteur par une vis de pression ;
2. fixation de la roue sur le coupleur avec une vis M4.

<p align="center">
  <img src="../../Images/seance06_chassis_roues.jpg" width="35%">
</p>
<p align="center"><i>Châssis avec les deux roues avant et la roue arrière droite montées</i></p>

### 2. Conception d'un « faux moteur » pour la roue arrière gauche

Le second moteur étant défectueux (voir séance 4), il n'y a plus rien à l'emplacement arrière gauche pour porter la roue. En attendant le moteur de remplacement, j'ai voulu pouvoir faire rouler la voiture rapidement avec un seul moteur. J'ai donc conçu sur Fusion une **pièce factice** qui prend la place du moteur et sert uniquement de support à un arbre et à la roue.

Cette pièce comprend :
- un corps cylindrique qui reprend l'encombrement du moteur, fixé au châssis comme le vrai moteur, avec 2 vis M3 sur la plaque de 5 mm ;
- une tige en métal qui sert d'arbre, sur laquelle se monte le coupleur hexagonal puis la roue ;
- une bague de réduction et une bague d'arrêt, qui guident et maintiennent la tige.

La tige métallique doit tourner librement dans les pièces imprimées, sans jeu excessif. Or l'impression 3D modifie légèrement les dimensions des trous (voir séance 3). Plutôt que de deviner le bon diamètre, j'ai modélisé 3 pièces de test (repérées I, II et III), percées de trous de diamètres légèrement différents. Une fois imprimées, j'essaierai la tige dans chacune et je reporterai le diamètre qui donne le meilleur ajustement sur les pièces du faux moteur, si nécessaire.


<p align="center">
  <img src="../../Images/seance06_faux_moteur_CAO.png" width="40%">
</p>
<p align="center"><i>Modélisation du faux moteur sur Fusion : corps (violet), bague de réduction (vert), bague d'arrêt (orange) et pièces de test de diamètre I, II et III (gris)</i></p>

### 3. Impression du faux moteur

J'ai lancé l'impression des pièces du faux moteur. L'impression ne s'est pas terminée pendant la séance : les pièces seront récupérées et montées lors de la prochaine séance si je n'aurais pas reçu mon deuxième moteur.

## ⚠️ Problèmes rencontrés et solutions

| Problème | Cause identifiée | Solution / piste |
|---|---|---|
| Pas de support pour la roue arrière gauche | Moteur défectueux, retiré du châssis | Conception et impression d'un faux moteur qui porte un arbre métallique, en attendant le moteur de remplacement |

## ➡️ Objectifs de la prochaine séance

- Récupérer les pièces du faux moteur et monter la roue arrière gauche
- Tester l'ajustement de la tige dans les pièces de test I, II et III et choisir le bon diamètre
- Réaliser le schéma de câblage, avec une alimentation séparée pour le servomoteur
- Souder les barrettes des ponts en H (DRV8833) et écrire un programme de test du moteur
