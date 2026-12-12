// Test d'un moteur avec un module DRV8833 (canal A : IN1/IN2 -> OUT1/OUT2)
// Commandes dans le moniteur serie (9600 bauds, fin de ligne "Nouvelle ligne") :
//   a 150  -> marche avant, vitesse 150 (0 a 255)
//   r 150  -> marche arriere, vitesse 150
//   s      -> roue libre (arret doux)
//   f      -> frein (arret sec)

const int PIN_IN1 = 5;   // vers IN1 du module (broche PWM)
const int PIN_IN2 = 6;   // vers IN2 du module (broche PWM)

void avancer(int vitesse) {
  digitalWrite(PIN_IN2, LOW);
  analogWrite(PIN_IN1, vitesse);
}

void reculer(int vitesse) {
  digitalWrite(PIN_IN1, LOW);
  analogWrite(PIN_IN2, vitesse);
}

void roueLibre() {
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
}

void freiner() {
  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, HIGH);
}

void setup() {
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  roueLibre();   // le moteur ne doit pas bouger au demarrage
  Serial.begin(9600);
  Serial.println("Commandes : a 0-255 (avant), r 0-255 (arriere), s (roue libre), f (frein)");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.length() == 0) return;

    char action = cmd.charAt(0);
    int vitesse = constrain(cmd.substring(1).toInt(), 0, 255);

    switch (action) {
      case 'a': avancer(vitesse); Serial.print("Avant, vitesse ");   Serial.println(vitesse); break;
      case 'r': reculer(vitesse); Serial.print("Arriere, vitesse "); Serial.println(vitesse); break;
      case 's': roueLibre();      Serial.println("Roue libre"); break;
      case 'f': freiner();        Serial.println("Frein"); break;
      default:  Serial.println("Commande inconnue");
    }
  }
}
