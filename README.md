# 🤖 Robot Autonome Labyrinthe — Projet Robotique ESIGELEC

> **Défi technique intensif (10 jours) :** Conception, câblage et programmation en C d'un robot autonome capable d'explorer un labyrinthe inconnu, d'éviter les obstacles, et de s'arrêter sur une cible lumineuse.
>
> 🏆 **Classement :** 4ᵉ sur 26 équipes

---

## 📺 Démonstration & Aperçu


  <img src="/photo_robot.png" alt="photo robot" width="45%" />
  &nbsp; &nbsp;
  <img src="/photo_labyrinthe.png" alt="photo labyrinthe" width="45%" />


*Pour voir la vidéo  du parcours du robot : [Cliquez ici pour voir la vidéo](https://youtube.com/shorts/RvMyh16eWAE?feature=share)*

---

## 🎯 Le Défi & Objectifs

Dans le cadre de notre formation à l'**ESIGELEC**, notre équipe de 6 étudiants a disposé de 20h étalées sur 10 jours pour rendre un robot entièrement autonome face à trois défis majeurs :
1. **Navigation autonome** dans un labyrinthe inconnu sans cartographie préalable.
2. **Évitement d'obstacles total** (murs, obstacles mobiles, détection du vide/trous).
3. **Reconnaissance de l'objectif** (photorésistance) et auto-correction pour un arrêt précis sur la cible lumineuse.

---

## 💼 Compétences & Méthodologie

![Compétences et méthodologie du projet Robotique](/competences_projet_robot.jpeg)

---

## 🛠️ Architecture Technique & Matériel

### Matériel & Composants
- **Microcontrôleur :** Texas Instruments **MSP430G2553** (Architecture 16-bits ultra-basse consommation).
- **Capteurs :**
  - Capteurs infrarouges (IR) pour la détection de proximité et le suivi des murs.
  - Photorésistances (LDR) montées pour la détection de la source lumineuse d'arrivée.
  - Capteurs de détection de vide / trous.
- **Actionneurs :** Deux moteurs CC avec contrôle de vitesse par modulation de largeur d'impulsion (PWM).

### Spécificités Logicielles (C Embarqué)
Le développement a été réalisé sous **Code Composer Studio (CCS)** en langage C bas niveau :
- **Registres & Bits :** Configuration directe des registres matériels (`P1DIR`, `P1OUT`, `ADC10CTL0`, etc.).
- **Acquisition Analogique (ADC) :** Conversion analogique-numérique (ADC10) pour la lecture des capteurs de lumière et de distance.
- **Machine à États Finis (FSM) :** Algorithme de décision réactif en boucle principale pour basculer entre les modes :
  - *Mode exploration / suivi de paroi*
  - *Mode évitement d'obstacle d'urgence*
  - *Mode alignement et approche de la cible lumineuse*
  - *Mode arrêt sécurisé*

---

## 👥 Équipe & Collaboration

Un projet réalisé en sprint intensif (plus de 20 heures encadrées + sessions autonomes) par :
- **Lucie Reichardt** *(Configuration ADC, calibration des capteurs, logique d'évitement)*
- Cédric Dossou-Yovo
- Akim Lamtamri
- Arianne Tetka
- Hilary Boco
- Believe Tossou

**Résultat :** 4ᵉ place sur 26 équipes lors des qualifications et de la course finale !
