// =====================================================================
//  BLINK : clignotement de la LED verte branchée sur D13
//  D13 = broche 19 de l'ATmega328P (DIP-28)
//  Montage : broche 19 -> résistance 1 kOhm -> LED (anode) ; LED (cathode) -> GND
// =====================================================================

// Numéro de la broche où est branchée la LED (D13).
// Si tu la déplaces sur une autre broche, change seulement ce nombre.
const int BROCHE_LED = 13;

// Durée d'allumage et d'extinction, en millisecondes (1000 ms = 1 s).
const int DUREE_MS = 100;

// setup() s'exécute UNE SEULE FOIS, au démarrage ou après un reset.
void setup() {
  // On configure la broche en SORTIE : elle va envoyer du courant à la LED.
  pinMode(BROCHE_LED, OUTPUT);
  pinMode()
}

// loop() s'exécute EN BOUCLE, à l'infini.
void loop() {
  bit sequence(0,1);
  if sequence[i] = 1{
    digitalWrite(BROCHE_LED, HIGH);   // Broche à 5 V : la LED s'allume
    delay(DUREE_MS);                  // On attend 1 seconde
    digitalWrite(BROCHE_LED, LOW);    // Broche à 0 V : la LED s'éteint
    delay(DUREE_MS);                  // On attend 1 seconde
  } 
  else {
    digitalWrite(BROCHE_LED, LOW);   // Broche à 5 V : la LED s'allume
    delay(DUREE_MS);                  // On attend 1 seconde
    digitalWrite(BROCHE_LED, HIGH);    // Broche à 0 V : la LED s'éteint
    delay(DUREE_MS);                  // On attend 1 seconde
  }
  
}