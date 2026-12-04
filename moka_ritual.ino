#include <Adafruit_NeoPixel.h>

const int PIN_RING = 6;
const int NUM_PIXELS = 12;                 // change to your ring (12, 16 or 24)
const int BUTTON = 2;
const int PIEZO = 5;
const unsigned long WAIT_SECONDS = 30;     // wait time (a real moka: about 240)
const unsigned long ALARM_SECONDS = 20;    // time to reach full red

Adafruit_NeoPixel ring(NUM_PIXELS, PIN_RING, NEO_GRB + NEO_KHZ800);

int target[NUM_PIXELS];

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(PIEZO, OUTPUT);
  randomSeed(analogRead(A0));
  ring.begin();
  ring.setBrightness(60);
  ring.clear();
  ring.show();
}

void loop() {
  if (digitalRead(BUTTON) == LOW) {
    ritual();
  }
}

bool premuto() {
  return digitalRead(BUTTON) == LOW;
}

uint32_t warm(int level) {
  level = constrain(level, 0, 255);
  return ring.Color(level, level * 2 / 5, level / 12);
}

void setAll(uint32_t color) {
  for (int i = 0; i < NUM_PIXELS; i++) {
    ring.setPixelColor(i, color);
  }
  ring.show();
}

// waits ms milliseconds, but returns true right away if the button is pressed
bool attesaOPressione(int ms) {
  for (int t = 0; t < ms; t++) {
    if (premuto()) return true;
    delay(1);
  }
  return false;
}

// bubbling and red that grow until the button is pressed
void spegniIlFuoco() {
  unsigned long start = millis();

  while (true) {
    float p = (millis() - start) / (ALARM_SECONDS * 1000.0);
    if (p > 1.0) p = 1.0;

    // the ring goes from orange to deep red
    int r = 120 + 135 * p;
    int g = 100 * (1.0 - p);
    setAll(ring.Color(r, g, 0));

    // one bubble: higher and longer as p grows
    int base = 300 + 300 * p;
    int glide = random(80, 200);
    int steps = random(4 + 6 * p, 9 + 8 * p);
    for (int s = 0; s < steps; s++) {
      tone(PIEZO, base + glide * s / steps);
      if (attesaOPressione(random(4, 9))) {
        noTone(PIEZO);
        return;
      }
    }
    noTone(PIEZO);

    // the pause gets shorter: bubbles get closer together
    int pausaMax = 40 + 160 * (1.0 - p);
    if (attesaOPressione(random(15, pausaMax))) return;
  }
}

void ritual() {
  // every LED gets its own brightness, never equal to the others
  for (int i = 0; i < NUM_PIXELS; i++) {
    target[i] = random(120, 256);
  }

  ring.clear();
  ring.show();

  // the wait: one LED at a time grows, the ones already on flicker
  unsigned long stepMs = WAIT_SECONDS * 1000UL / NUM_PIXELS;
  for (int i = 0; i < NUM_PIXELS; i++) {
    unsigned long start = millis();
    while (millis() - start < stepMs) {
      float p = (millis() - start) / (float)stepMs;
      ring.setPixelColor(i, warm(target[i] * p));
      for (int j = 0; j < i; j++) {
        ring.setPixelColor(j, warm(target[j] + random(-25, 26)));
      }
      ring.show();
      delay(80);
    }
  }

  // the moka is ready: bubbling and growing red until the fire is turned off
  delay(1000);
  spegniIlFuoco();

  // fire off: the red fades out slowly
  for (int l = 255; l >= 0; l--) {
    setAll(ring.Color(l, 0, 0));
    delay(12);
  }

  // wait for the finger to leave the button, so it does not restart
  while (premuto()) delay(10);
  delay(300);
}
