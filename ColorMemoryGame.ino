#define NUM_LEDS 4

const int ledPins[NUM_LEDS] = {2, 3, 4, 5};     // LEDs: D2–D5
const int buttonPins[NUM_LEDS] = {6, 7, 8, 9};  // Game buttons: D6–D9
const int startButtonPin = 10;                  // Start button: D10
const int buzzerPin = 11;                       // Buzzer: D11

int sequence[10]; // Stores random pattern (max 10 for Nightmare)
int difficulty = 1; // Start at Story Mode

const int totalModes = 5; // Story → Easy → Normal → Hard → Nightmare
const int ledsPerMode[5] = {3, 5, 6, 8, 10};    // LEDs per mode
const int ledOnTime[5]   = {800, 600, 400, 250, 150}; // LED display speed

void setup() {
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(ledPins[i], OUTPUT);
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
  pinMode(startButtonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);

  welcomeAnimation();
}

void loop() {
  if (digitalRead(startButtonPin) == LOW) {
    delay(300);
    playSimonGame();
  }
}

void playSimonGame() {
  difficulty = 1;

  while (difficulty <= totalModes) {
    randomSeed(millis());
    int count = ledsPerMode[difficulty - 1];

    for (int i = 0; i < count; i++) {
      sequence[i] = random(0, NUM_LEDS);
    }

    showSequence(count);

    if (!getPlayerInput(count)) {
      gameOver();
      return;
    }

    victorySound();
    difficulty++;
  }
  finalVictory();
}

void showSequence(int count) {
  for (int i = 0; i < count; i++) {
    digitalWrite(ledPins[sequence[i]], HIGH);
    tone(buzzerPin, 1000);
    delay(ledOnTime[difficulty - 1]);
    digitalWrite(ledPins[sequence[i]], LOW);
    noTone(buzzerPin);
    delay(200);
  }
}

bool getPlayerInput(int count) {
  for (int i = 0; i < count; i++) {
    int btn = waitForButton();
    if (btn != sequence[i]) return false;
  }
  return true;
}

int waitForButton() {
  while (true) {
    for (int i = 0; i < NUM_LEDS; i++) {
      if (digitalRead(buttonPins[i]) == LOW) {
        flashLED(i);
        tone(buzzerPin, 1500, 100);
        while (digitalRead(buttonPins[i]) == LOW); // Wait for release
        delay(100); // Debounce
        return i;
      }
    }
  }
}

void flashLED(int index) {
  digitalWrite(ledPins[index], HIGH);
  delay(200);
  digitalWrite(ledPins[index], LOW);
}

void victorySound() {
  for (int i = 1000; i <= 2000; i += 300) {
    tone(buzzerPin, i, 150);
    delay(200);
  }
}

void gameOver() {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < NUM_LEDS; j++) digitalWrite(ledPins[j], HIGH);
    tone(buzzerPin, 500 + i * 200, 200);
    delay(250);
    for (int j = 0; j < NUM_LEDS; j++) digitalWrite(ledPins[j], LOW);
    delay(200);
  }
}

void finalVictory() {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < NUM_LEDS; j++) {
      digitalWrite(ledPins[j], HIGH);
      tone(buzzerPin, 800 + j * 400, 100);
      delay(150);
      digitalWrite(ledPins[j], LOW);
    }
  }
}

void welcomeAnimation() {
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < NUM_LEDS; j++) {
      digitalWrite(ledPins[j], HIGH);
      tone(buzzerPin, 2000, 50);
      delay(100);
      digitalWrite(ledPins[j], LOW);
    }
  }
}
