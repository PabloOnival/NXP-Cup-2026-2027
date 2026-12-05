// Test du servomoteur MG996R
#include <Servo.h>

const int PIN_SERVO = 9;
Servo direction;

void setup() {
  direction.attach(PIN_SERVO);
  Serial.begin(9600);
  Serial.println("Tape un angle entre 0 et 180 puis Entree");
  direction.write(90);          // position centrale
}

void loop() {
  if (Serial.available() > 0) {
    String texte = Serial.readStringUntil('\n');  
    texte.trim();                                  
    if (texte.length() > 0) {                      
      int angle = texte.toInt();
      if (angle >= 0 && angle <= 180) {
        direction.write(angle);
        Serial.print("Angle : ");
        Serial.println(angle);
      } else {
        Serial.println("Angle hors limites (0-180)");
      }
    }
  }
}
