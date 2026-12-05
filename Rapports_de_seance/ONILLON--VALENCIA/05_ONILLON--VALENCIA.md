# Séance 05 – Pablo ONILLON--VALENCIA – 04/12/2026 (matin)

## 🎯 Objectifs de la séance

- Poursuivre l'assemblage
- Réaliser le schéma de câblage (Arduino, pont en H, moteurs, servomoteur, batterie)
- Écrire un premier programme Arduino testé sur table : commande du servomoteur de direction

### Bilan des objectifs

| Objectif | Résultat |
|---|---|
| Poursuivre l'assemblage | ✅ Montage des roues avant |
| Réaliser le schéma de câblage | ⚠️ Reporté, mais l'incident USB a mis en évidence la nécessité d'une alimentation séparée pour le servomoteur |
| Premier programme Arduino : servomoteur | ✅ Programme écrit et testé |

## 🔧 Travail réalisé

### 1. Programme de test du servomoteur

J'ai écrit un premier programme pour commander le servomoteur de direction depuis l'IDE Arduino : je tape un angle entre 0 et 180°, puis le servomoteur se place à cet angle.

Fonctionnement du programme :
- la bibliothèque Servo génère le signal de commande sur la broche 9 ;
- au démarrage, le servomoteur se place à 90°, position centrale de la direction ;
- l'angle saisi est lu, vérifié (entre 0 et 180°), puis envoyé au servomoteur ; un message signale les valeurs hors limites.

Dans une première version, le servomoteur revenait à 0° après chaque angle : le caractère de fin de ligne envoyé par le moniteur série était lu comme une seconde valeur, égale à 0. J'ai corrigé ce problème en lisant toute la ligne avec `Serial.readStringUntil('\n')`, puis en supprimant les caractères de fin de ligne avec `trim()`.

Le programme complet est disponible dans [Codes/Phase1_Arduino/test_servo](../../Codes/Phase1_Arduino/test_servo/test_servo.ino).

### 2. Câblage et test du servomoteur

Le servomoteur est branché sur l'Arduino :

| Fil du servomoteur | Branchement |
|---|---|
| Orange (signal) | Broche 9 |
| Rouge (+) | 5 V de l'Arduino |
| Marron (masse) | GND |

En exécutant le programme, le servomoteur se place correctement aux angles demandés, donc le programme semble correct.

<p align="center">
  <img src="../../Images/seance05_servo_cablage.jpg" width="35%">
</p>
<p align="center"><i>Câblage du servomoteur MG996R sur le shield de l'Arduino</i></p>

### 3. Panne des ports USB de l'ordinateur

Lors des tests, j'ai envoyé rapidement des consignes très éloignées (0°, puis 180°, puis 0°…), sans laisser au servomoteur le temps d'atteindre chaque position. Juste après, tous les ports USB de mon ordinateur ont cessé de fonctionner.

**Analyse de la cause** : le servomoteur était alimenté par la broche 5 V de l'Arduino, elle-même alimentée par le port USB de l'ordinateur. Après recherche, un port USB 2.0 fournit normalement 500 mA, alors qu'un MG996R peut demander 1 à 2,5 A lorsqu'il démarre ou force. Les changements de consigne rapides l'ont fait démarrer et forcer en continu, donc je suppose que ces pics de courant ont très probablement déclenché la protection contre les surintensités des ports USB, voire les ont endommagés.

Par la suite, le servomoteur ne devra plus être alimenté par l'Arduino. Il me faudra une alimentation séparée de 5 à 6 V, dont la masse sera reliée à celle de l'Arduino.

Ne pouvant plus téléverser de programme, j'ai poursuivi la séance sur l'assemblage.

### 4. Assemblage des roues avant

Mes roues n'étant pas encore livrées, j'utilise temporairement des roues disponibles en salle, en attendant de recevoir les miennes.

Pour chaque roue avant :
1. insertion du moyeu hexagonal dans le roulement ;
2. insertion de cet ensemble dans la fusée ;
3. mise en place de la fusée sur l'axe de fusée fixé au châssis ;
4. fixation de la roue sur le moyeu avec une vis M3 × 10 mm.

Les fusées ne sont pas encore maintenues, elles le seront une fois la plaque supérieure du châssis fixée.

<p align="center">
  <img src="../../Images/seance05_roulement.jpg" width="30%">
  <img src="../../Images/seance05_fusee_moyeu.jpg" width="30%">
</p>
<p align="center"><i>Roulement inséré dans la fusée – Fusée avec le moyeu hexagonal</i></p>

## ⚠️ Problèmes rencontrés et solutions

| Problème | Cause identifiée | Solution / piste |
|---|---|---|
| Le servomoteur revenait à 0° après chaque angle | Le caractère de fin de ligne était lu comme une valeur 0 par `Serial.parseInt()` | Lecture de la ligne complète avec `readStringUntil('\n')` puis `trim()` |
| Plus aucun port USB de l'ordinateur ne fonctionne | Servomoteur alimenté par l'USB : ses pics de courant (jusqu'à environ 2,5 A) dépassent les 500 mA d'un port USB | Alimenter le servomoteur par une source séparée de 5 à 6 V avec une masse commune ; poursuivre la programmation sur un autre ordinateur |

## ➡️ Objectifs de la prochaine séance

- Monter la roue arrière sur le moteur
- Trouver une solution pour monter la seconde roue arrière
