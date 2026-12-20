#include <msp430.h>
#include <math.h>

// Seuils
#define SEUIL_AVANT_PROCHE_V 2.2f  // obstacle devant (7-8 cm)
#define SEUIL_LATERAL_V 1.8f       // obstacle lateral (6-8 cm)
#define SEUIL_TROU  0.66f  // en dessous, y'a un trou

// Nouvelle constante : tension cible pour la droite
#define TENSION_CIBLE_DROITE 1.8f  // a calibrer experimentalement (~10 cm du mur droit)

// ---------- PWM / moteurs ----------
void initPWM() {
    P2DIR |= BIT2 | BIT4;
    P2SEL |= BIT2 | BIT4;

    TA1CCR0 = 1000 - 1;
    TA1CCTL1 = OUTMOD_7;
    TA1CCTL2 = OUTMOD_7;

    TA1CCR1 = 0;
    TA1CCR2 = 0;

    TA1CTL = TASSEL_2 | MC_1;
}

void set_vitesse(unsigned int duty) {
    if (duty > TA1CCR0) duty = TA1CCR0;
    TA1CCR1 = duty;
    TA1CCR2 = duty;
}

void avancer() {
    P2DIR |= BIT1;
    P2OUT &= ~BIT1;

    P2DIR |= BIT5;
    P2OUT |= BIT5;
}

void reculer() {
    P2DIR |= BIT1;
    P2OUT |= BIT1;
    P2DIR |= BIT5;
    P2OUT &= ~BIT5;
}


void tournerDroite() {
    P2DIR |= BIT1;
    P2OUT &= ~BIT1;

    P2DIR |= BIT5;
    P2OUT &= ~BIT5;
}

void tournerGauche() {
    P2DIR |= BIT1;
    P2OUT |= BIT1;

    P2DIR |= BIT5;
    P2OUT |= BIT5;
}

void stop() {
    set_vitesse(0);
}

// ---------- ADC helper ----------
static inline float lire_tension(unsigned int canal) {
    unsigned int v;
    ADC_Demarrer_conversion(canal);
    v = ADC_Lire_resultat();
    return (v * 3.3f) / 1023.0f;
}

// ---------- Calibrage uniquement par rapport a la droite ----------
void calibrer_position_droite() {
    float tR, tF;
    int nbCorrections = 0; // compteur d'hesitations

    do {
        tR = lire_tension(5); // droite
        tF = lire_tension(3); // avant

        // Si obstacle devant -> sortir du calibrage
        if (tF > SEUIL_AVANT_PROCHE_V) {
            stop();
            return; // logique obstacle geree dans main()
        }

        if (tR > TENSION_CIBLE_DROITE + 0.3f) {
            tournerGauche(); set_vitesse(1000); __delay_cycles(48000);
            nbCorrections++;
        } else if (tR < TENSION_CIBLE_DROITE - 0.3f) {
            tournerDroite(); set_vitesse(1000); __delay_cycles(48000);
            nbCorrections++;
        }

        set_vitesse(0);

        // Si le robot hesite trop -> avancer 0,5 s pour casser la boucle
        if (nbCorrections >= 3) {
            avancer();
            set_vitesse(1000);
            __delay_cycles(250000); // avance forcee ~0,5 s
            stop();
            nbCorrections = 0; // reset compteur
        }

    } while (fabs(tR - TENSION_CIBLE_DROITE) > 0.3f);

    // Une fois centre -> avancer
    avancer();
    set_vitesse(1000);
}

// ---------- Demi-tour fluide ----------
void demiTour() {
    do {
            reculer();
            set_vitesse(500);
            _delay_cycles(500000);
            avancer();
            tournerDroite();
            set_vitesse(1000);
            __delay_cycles(750000);

        }  while (lire_tension(3) > SEUIL_AVANT_PROCHE_V) ;
    // Tourner a droite en continu tant que l'avant est bloque
    stop(); // des que l'avant est libre -> arret
    __delay_cycles(25000); // stabilisation capteurs
}



int trou_detecte(void)
{
    float t = lire_tension(2);   // A2 : capteur de lumière au sol
    return (t < SEUIL_TROU);
}

// ---------- MAIN ----------
int main(void) {

    float tensionF, tensionR, tensionL;
    float tensionPlafond;

    WDTCTL = WDTPW | WDTHOLD;

    P1DIR &= ~(BIT2 | BIT3 | BIT4 | BIT5 | BIT7);
    P1SEL |= (BIT2 | BIT3 | BIT4 | BIT5 | BIT7);
    P1SEL2 |= BIT7;

    ADC_init();
    initPWM();

    tensionPlafond = lire_tension(7);



    while (tensionPlafond < 3.0f) {
        if (!trou_detecte()){

        tensionF = lire_tension(3); // avant
        tensionR = lire_tension(5); // droite
        tensionL = lire_tension(4); // gauche
        tensionPlafond = lire_tension(7);


        // Cas special : trois obstacles
        if (tensionF > SEUIL_AVANT_PROCHE_V &&
            tensionR > SEUIL_LATERAL_V &&
            tensionL > SEUIL_LATERAL_V) {

            stop();

            // Rotation droite jusqu'a ce que l'avant soit libre
            demiTour();

            stop();
            calibrer_position_droite();
        }

        // Obstacle devant
        else if (tensionF > SEUIL_AVANT_PROCHE_V) {

            stop();

            // Si la droite est libre -> droite
            if (tensionR <= SEUIL_LATERAL_V) {
                tournerDroite();
                set_vitesse(1000);
                __delay_cycles(350500);
            }
            // Sinon droite bloquee -> tourner a gauche
            else {
                tournerGauche();
                set_vitesse(1000);
                __delay_cycles(350500);
            }

            stop();
            calibrer_position_droite();
        }

        // Pas d'obstacle devant
        else {

            calibrer_position_droite();

            __delay_cycles(50000); // avance un peu
            stop();

            // Correction si trop proche du mur droit
            if (tensionR > SEUIL_LATERAL_V) {
                tournerGauche();
                set_vitesse(1000);
                __delay_cycles(75000);
            }

            calibrer_position_droite();
        }

        __delay_cycles(25000);
        tensionPlafond = lire_tension(7);

    } else {
            demiTour();
        }
    }set_vitesse(0);

}
