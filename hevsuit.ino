#include "DFRobotDFPlayerMini.h"

#define RX_PIN 9   // DFPlayer RX → ESP32-C3 GPIO3
#define TX_PIN 10  // DFPlayer TX → ESP32-C3 GPIO4

#define BUTTON1_PIN 8  // Button 1 (manual play: track 35)
#define BUTTON2_PIN 7  // Button 2 (random play)
#define PIEZO_PIN 1    // Single Piezo (ADC)


//WARNING- THIS CODE IS AI GENERATED. I used an esp32c3 super mini for this project. I also used a DFplayer mini, two piezo discs sensors and a pam8403.

// --- OBJECTS ---
HardwareSerial dfSerial(1);
DFRobotDFPlayerMini myDFPlayer;

// --- CONFIG ---
const int totalTracks = 42;
unsigned long lastPlay = 0;
unsigned long playLockUntil = 0;
int trackDelay = 9000;
bool bootPlayed = false;

int piezoThreshold = 999; // sensitivity threshold (adjust!)
const unsigned long impactCooldown = 700; // ms between valid hits

// --- SETUP ---
void setup() {
  Serial.begin(115200);
  dfSerial.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);
  delay(500);

  pinMode(BUTTON1_PIN, INPUT_PULLUP);
  pinMode(BUTTON2_PIN, INPUT_PULLUP);
  pinMode(PIEZO_PIN, INPUT);  // make sure ADC pin is defined as input

  Serial.println("Booting DFPlayer...");
  if (!myDFPlayer.begin(dfSerial)) {
    Serial.println("DFPlayer not detected!");
    while (true);
  }

  Serial.println("DFPlayer ready!");
  myDFPlayer.volume(8);

  // Bootup sequence
  myDFPlayer.play(2);
  bootPlayed = true;
  Serial.println("Bootup sequence started...");
  delay(30000);
  Serial.println("Bootup sequence complete!");

  lastPlay = millis();
  playLockUntil = millis() + 30000;
}

// --- LOOP ---
void loop() {
  // BUTTON 1
  if (digitalRead(BUTTON1_PIN) == LOW) {
    Serial.println("Button 1 pressed - Playing track 36 (interrupt)");
    myDFPlayer.stop();
    delay(5);
    myDFPlayer.play(37);
    playLockUntil = millis() + 6000;
    delay(200);
    return;
  }

  // BUTTON 2
  if (digitalRead(BUTTON2_PIN) == LOW) {
    int randTrack = random(2, totalTracks + 1);
    Serial.print("Button 2 pressed - Random track: ");
    Serial.println(randTrack);
    myDFPlayer.play(randTrack);
    playLockUntil = millis() + 8000;
    delay(200);
    return;
  }

  // --- PIEZO IMPACT DETECTION ---
  int impactValue = analogRead(PIEZO_PIN);
  static unsigned long lastImpactTime = 0;

  if (impactValue > piezoThreshold && millis() - lastImpactTime > impactCooldown && millis() > playLockUntil) {
    Serial.print("Impact detected! Strength: ");
    Serial.println(impactValue);

    int impactTrack = random(3, 13); // tracks 3–12
    myDFPlayer.play(impactTrack);

    lastImpactTime = millis();
    playLockUntil = millis() + 6000;
    lastPlay = millis();
  }

  // --- IDLE CHATTER ---
  if (millis() > playLockUntil && millis() - lastPlay > trackDelay) {
    int nextTrack = random(13, 43);
    myDFPlayer.play(nextTrack);
    Serial.print("Idle track: ");
    Serial.println(nextTrack);

    lastPlay = millis();
    playLockUntil = millis() + 8000;
    trackDelay = random(20000, 50000);
  }
}
