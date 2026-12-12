/*
 * Joystick transmitter: Arduino Uno + HW-504 + HC-05
 *
 * Packet format: 1 command byte (F, B, L, R, S, M) followed by 1 speed byte.
 */

#include <SoftwareSerial.h>

SoftwareSerial BTSerial(8, 9); // RX, TX

const int PIN_VRX = A0;
const int PIN_VRY = A1;
const int PIN_SW  = 2;   // joystick button, toggles drive mode

const int JOY_MERKEZ = 512;  // joystick center
const int OLU_BOLGE = 50;    // dead zone
const int HIZ_MIN = 60;
const int HIZ_MAX = 255;

char oncekiKomut = ' ';
int oncekiHiz = 0;
unsigned long sonButonZamani = 0;

void setup() {
  Serial.begin(38400);
  BTSerial.begin(9600);

  pinMode(PIN_SW, INPUT_PULLUP);

  Serial.println("--- HW-504 KUMANDA BASLATILDI ---");
}

void loop() {
  if (digitalRead(PIN_SW) == LOW) {
    if (millis() - sonButonZamani > 500) { // debounce
      BTSerial.write('M');
      BTSerial.write((byte)0);
      Serial.println("Mod Degistirildi -> M");
      sonButonZamani = millis();
    }
  }

  int xDeger = analogRead(PIN_VRX);
  int yDeger = analogRead(PIN_VRY);

  char anlikKomut = 'S';
  int anlikHiz = 0;

  // Y axis (forward/back) takes priority over X axis (turn)
  if (yDeger < (JOY_MERKEZ - OLU_BOLGE)) {
    anlikKomut = 'F';
    anlikHiz = map(yDeger, (JOY_MERKEZ - OLU_BOLGE), 0, HIZ_MIN, HIZ_MAX);
  }
  else if (yDeger > (JOY_MERKEZ + OLU_BOLGE)) {
    anlikKomut = 'B';
    anlikHiz = map(yDeger, (JOY_MERKEZ + OLU_BOLGE), 1023, HIZ_MIN, HIZ_MAX);
  }
  else if (xDeger < (JOY_MERKEZ - OLU_BOLGE)) {
    anlikKomut = 'L';
    anlikHiz = 180;
  }
  else if (xDeger > (JOY_MERKEZ + OLU_BOLGE)) {
    anlikKomut = 'R';
    anlikHiz = 180;
  }
  else {
    anlikKomut = 'S';
    anlikHiz = 0;
  }

  anlikHiz = constrain(anlikHiz, 0, 255);

  // Send only on change
  if (anlikKomut != oncekiKomut || abs(anlikHiz - oncekiHiz) > 4) {

    BTSerial.write(anlikKomut);
    BTSerial.write((byte)anlikHiz);

    Serial.print("Komut: "); Serial.print(anlikKomut);
    Serial.print(" | Hiz: "); Serial.println(anlikHiz);

    oncekiKomut = anlikKomut;
    oncekiHiz = anlikHiz;
  }

  delay(20);
}
