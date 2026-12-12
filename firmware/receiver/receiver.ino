/*
 * Car receiver: Arduino Uno + L298N + HC-06 + 2x ultrasonic sensor
 *
 * Packet format: 1 command byte (F, B, L, R, S, M) followed by 1 speed byte.
 */

#include <SoftwareSerial.h>

SoftwareSerial BTSerial(10, 11); // RX, TX

// L298N
const int SOL_IN1 = 2;
const int SOL_IN2 = 3;
const int SAG_IN3 = 4;
const int SAG_IN4 = 5;
const int PWM_SOL = 6;
const int PWM_SAG = 9;

// Ultrasonic sensors: front (ON), rear (ARKA)
const int TRIG_ON = 12;
const int ECHO_ON = 13;
const int TRIG_ARKA = A1;
const int ECHO_ARKA = A0;

char anlikKomut = 'S';
int anlikHiz = 0;
bool otonomMod = false;
unsigned long sonMesajZamani = 0;

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);

  pinMode(SOL_IN1, OUTPUT); pinMode(SOL_IN2, OUTPUT);
  pinMode(SAG_IN3, OUTPUT); pinMode(SAG_IN4, OUTPUT);
  pinMode(PWM_SOL, OUTPUT); pinMode(PWM_SAG, OUTPUT);

  pinMode(TRIG_ON, OUTPUT); pinMode(ECHO_ON, INPUT);
  pinMode(TRIG_ARKA, OUTPUT); pinMode(ECHO_ARKA, INPUT);

  Serial.println("--- ROBOT BASLATILDI (Baglanti Bekleniyor) ---");
  dur();
}

void loop() {

  if (BTSerial.available() > 0) {
    char gelen = BTSerial.read();

    // Accept only command letters so a speed byte is not read as a command
    if (gelen == 'F' || gelen == 'B' || gelen == 'L' || gelen == 'R' || gelen == 'S' || gelen == 'M') {

      // Wait up to 10 ms for the speed byte
      unsigned long bekleme = millis();
      while(BTSerial.available() == 0 && millis() - bekleme < 10);

      if (BTSerial.available() > 0) {
        int gelenHiz = BTSerial.read();

        if (gelen == 'M') {
          otonomMod = !otonomMod;
          dur();
          Serial.print("MOD DEGISTI: ");
          Serial.println(otonomMod ? "OTONOM" : "MANUEL");
        }
        else {
          if (!otonomMod) {
            anlikKomut = gelen;
            anlikHiz = gelenHiz;

            Serial.print("Komut: "); Serial.print(anlikKomut);
            Serial.print(" | Hiz: "); Serial.println(anlikHiz);
          }
        }
        sonMesajZamani = millis();
      }
    }
  }

  if (otonomMod) {
    otonomSurus();
  } else {
    manuelSurus();
  }
}

// Manual drive, stops if the sensor in the travel direction reads < 15 cm
void manuelSurus() {
  int mesafeOn = mesafeOlc(TRIG_ON, ECHO_ON);
  int mesafeArka = mesafeOlc(TRIG_ARKA, ECHO_ARKA);

  if (anlikKomut == 'F' && mesafeOn < 15 && mesafeOn > 0) {
    dur();
    Serial.println("ENGEL ALGILANDI (ON)");
  }
  else if (anlikKomut == 'B' && mesafeArka < 15 && mesafeArka > 0) {
    dur();
    Serial.println("ENGEL ALGILANDI (ARKA)");
  }
  else {
    motorHiz(anlikHiz);
    yonlendir(anlikKomut);
  }
}

void otonomSurus() {
  int mesafeOn = mesafeOlc(TRIG_ON, ECHO_ON);

  if (mesafeOn < 25 && mesafeOn > 0) {
    dur();
    delay(200);
    akilliManevra();
  } else {
    motorHiz(120);
    ileri();
  }
}

// Back up, measure right and left, turn toward the longer distance
void akilliManevra() {
  motorHiz(130);
  geri(); delay(400);
  dur(); delay(200);

  sag(); delay(400); dur();
  int sagMesafe = mesafeOlc(TRIG_ON, ECHO_ON);

  sol(); delay(800); dur();
  int solMesafe = mesafeOlc(TRIG_ON, ECHO_ON);

  sag(); delay(400); dur(); // back to center

  if (sagMesafe > solMesafe) {
    sag(); delay(400);
  } else {
    sol(); delay(400);
  }
}

void yonlendir(char k) {
  switch(k) {
    case 'F': ileri(); break;
    case 'B': geri(); break;
    case 'L': sol(); break;
    case 'R': sag(); break;
    case 'S': dur(); break;
  }
}

void motorHiz(int h) {
  analogWrite(PWM_SOL, h);
  analogWrite(PWM_SAG, h);
}

void ileri() {
  digitalWrite(SOL_IN1, HIGH); digitalWrite(SOL_IN2, LOW);
  digitalWrite(SAG_IN3, HIGH); digitalWrite(SAG_IN4, LOW);
}
void geri() {
  digitalWrite(SOL_IN1, LOW); digitalWrite(SOL_IN2, HIGH);
  digitalWrite(SAG_IN3, LOW); digitalWrite(SAG_IN4, HIGH);
}
void sol() { // turn in place
  digitalWrite(SOL_IN1, LOW); digitalWrite(SOL_IN2, HIGH);
  digitalWrite(SAG_IN3, HIGH); digitalWrite(SAG_IN4, LOW);
}
void sag() { // turn in place
  digitalWrite(SOL_IN1, HIGH); digitalWrite(SOL_IN2, LOW);
  digitalWrite(SAG_IN3, LOW); digitalWrite(SAG_IN4, HIGH);
}
void dur() {
  digitalWrite(SOL_IN1, LOW); digitalWrite(SOL_IN2, LOW);
  digitalWrite(SAG_IN3, LOW); digitalWrite(SAG_IN4, LOW);
}

// Distance in cm, 999 if there is no echo or it is out of range
int mesafeOlc(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long sure = pulseIn(echoPin, HIGH, 30000);
  int mesafe = sure * 0.034 / 2;

  if (mesafe == 0 || mesafe > 400) return 999;
  return mesafe;
}
