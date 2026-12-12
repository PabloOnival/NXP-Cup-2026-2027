# Séance 07 – Pablo ONILLON--VALENCIA – 11/12/2026

## 🎯 Objectifs de la séance

- Récupérer les pièces du faux moteur et monter la roue arrière gauche
- Tester l'ajustement de la tige dans les pièces de test I, II et III et choisir le bon diamètre
- Réaliser le schéma de câblage, avec une alimentation séparée
- Souder les barrettes des ponts en H (DRV8833) et écrire un programme de test du moteur

### Bilan des objectifs

| Objectif | Résultat |
|---|---|
| Monter la roue arrière gauche | ❌ Pièces du faux moteur inutilisables, deux réimpressions nécessaires |
| Tester les pièces de test I, II et III | ✅ Aucune ne laisse passer la tige : diamètres revus |
| Schéma de câblage avec alimentation séparée | ✅ Réalisé pour le test d'un moteur avec un pont en H |
| Souder les ponts en H et programme de test du moteur | ⚠️ Ponts en H soudés et programme écrit, mais le moteur ne tourne pas encore |

## 🔧 Travail réalisé

### 1. Faux moteur : première version

J'ai récupéré les pièces du faux moteur imprimées lors de la séance 6. La tige métallique servant d'arbre, récupérée au fablab (diamètre 1,98 mm, longueur 36,98 mm), ne rentre pas dans le côté plat de la bague de réduction, ni dans aucune autre pièce, y compris les trois pièces de test I, II et III. Les trous sont donc tous trop petits.

J'ai fait corriger les diamètres sur Fusion, avec l'aide de l'IA car je n'ai mon ordinateur pour accéder à fusion, puis j'ai réimprimé toutes les pièces.

### 2. Soudure des barrettes des ponts en H

J'ai soudé les barrettes de broches sur 2 modules DRV8833, puce sur le dessus, pour les enfoncer sur une plaque d'essai et faire des tests.

<p align="center">
  <img src="../../Images/seance07_ponts_H_soudes.jpg" width="25%">
</p>
<p align="center"><i>Module DRV8833 après soudure de ses barrettes</i></p>

### 3. Programme de test du moteur

J'ai écrit, avec l'aide d'une IA, un programme pour piloter un moteur à travers le pont en H depuis le moniteur série :

| Commande | Action | Signaux envoyés |
|---|---|---|
| `a 150` | Marche avant, vitesse 150 (sur 255) | PWM sur IN1, IN2 à 0 |
| `r 150` | Marche arrière, vitesse 150 | PWM sur IN2, IN1 à 0 |
| `s` | Roue libre | IN1 et IN2 à 0 |
| `f` | Frein | IN1 et IN2 à 1 |

Le pont en H inverse le sens de rotation selon l'entrée qui reçoit le signal. La vitesse est réglée par PWM (`analogWrite`, de 0 à 255) : plus la valeur est grande, plus la tension moyenne appliquée au moteur est élevée. Au démarrage, le moteur est mis en roue libre pour qu'il ne bouge pas.

Le programme complet est disponible dans [Codes/Phase1_Arduino/test_moteur_DRV8833](../../Codes/Phase1_Arduino/test_moteur_DRV8833/test_moteur_DRV8833.ino).

### 4. Schéma et réalisation du câblage

Cette fois, le moteur est alimenté par une alimentation externe (chargeur 5 V – 2 A relié par un adaptateur jack vers bornier à vis), et non par l'Arduino. J'ai vérifié la tension qu'il délivré au multimètre (+5,37 V).

<p align="center">
  <img src="../../Images/seance07_schema_DRV8833.png" width="50%">
</p>
<p align="center"><i>Brochage du module DRV8833 et branchements utilisés</i></p>

| Broche du DRV8833 | Branchement |
|---|---|
| IN1 | Broche D5 de l'Arduino (PWM) |
| IN2 | Broche D6 de l'Arduino (PWM) |
| VCC | + de l'alimentation externe |
| GND | − de l'alimentation externe **et** GND de l'Arduino (masse commune) |
| EEP | 5 V de l'Arduino (sortie du mode veille) |
| OUT1 / OUT2 | Les deux fils du moteur |
| IN3, IN4, OUT3, OUT4, ULT | Non utilisées (un seul moteur pour ce test) |

<p align="center">
  <img src="../../Images/seance07_cablage_module.jpeg" width="25%">
  <img src="../../Images/seance07_cablage_ensemble.jpeg" width="25%">
</p>
<p align="center"><i>Module DRV8833 câblé sur la plaque d'essai – Vue d'ensemble du montage</i></p>

### 5. Recherche de la panne

Une fois tout branché, **le moteur ne tourne pas**, même à la vitesse maximale (`a 255` et `r 255`). J'ai procédé par élimination :

| Vérification | Résultat | Conclusion |
|---|---|---|
| Moteur branché directement sur l'alimentation externe | La roue tourne | Moteur et alimentation fonctionnels |
| Réponses de l'Arduino dans le moniteur série | Les commandes sont bien reçues et interprétées | Programme fonctionnel |
| Remplacement par le second module DRV8833 | Même résultat | Problème commun aux deux modules ou au câblage |
| EEP reliée directement au + de l'alimentation externe | Sans effet | Le mode veille n'est probablement pas en cause |

Je n'ai pas pu conclure pendant la séance. Les **soudures des barrettes** sont le suspect principal : la même méthode a été utilisée pour les deux modules, et une soudure ratée empêcherait le courant d'arriver à la puce.

### 6. Faux moteur : deuxième version

J'ai récupéré la deuxième impression : la tige traverse désormais le corps, la bague de réduction et la bague d'arrêt. Mais en modifiant les diamètres, les trous de fixation des vis M3 qui relient le corps au châssis ont eux aussi été réduits : les vis ne passent plus. L'IA a corrigé ce défaut mais je n'ai pas eu le temps de lancer la nouvelle impression.

<p align="center">
  <img src="../../Images/seance07_faux_moteur_v1.jpg" width="25%">
  <img src="../../Images/seance07_faux_moteur_v2.jpg" width="30%">
  <img src="../../Images/seance07_faux_moteur_tige.jpg" width="30%">
</p>
<p align="center"><i>Première version (blanche) : la tige ne passe pas – Deuxième version (noire) – Tige traversant le corps, la bague de réduction et la bague d'arrêt</i></p>

## ⚠️ Problèmes rencontrés et solutions

| Problème | Cause identifiée | Solution / piste |
|---|---|---|
| La tige ne rentre dans aucune pièce du faux moteur (version 1) | Trous trop petits par rapport à la tige de 1,98 mm | Diamètres agrandis sur Fusion, puis réimpression |
| Les vis M3 ne passent plus dans le corps (version 2) | Les trous de fixation ont été réduits en même temps que les autres diamètres | Trous corrigés, impression à lancer |
| Le moteur ne tourne pas à travers le pont en H | Non identifiée : moteur, alimentation, programme et mode veille écartés ; soudures des barrettes suspectées | Mesures au multimètre sur le module : tension VCC–GND, EEP–GND, puis OUT1–OUT2 pendant une commande `a 255` |

## ➡️ Objectifs de la prochaine séance

- Trouver la panne du pont en H par des mesures au multimètre, en commençant par remettre EEP sur le 5 V de l'Arduino
- Imprimer le faux moteur corrigé et monter la roue arrière gauche
- Compléter le schéma de câblage : servomoteur avec alimentation séparée et second moteur
