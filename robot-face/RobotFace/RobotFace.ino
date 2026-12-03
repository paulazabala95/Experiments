/*
  RobotFace - cute animated robot face
  Board: Waveshare ESP32-S3-Touch-LCD-1.46 (412x412 round screen, SPD2010)

  Look: round white eyes with eyelashes, happy as the home face.
  Moods: Happy, Neutral, Sad, Surprised, Sleepy, Angry, Love, Shy.

  The robot lives on its own: it is mostly happy, has little mood
  moments (shy, love, surprised...), and falls asleep after a while,
  then wakes up again.

  Bonus: open Tools > Serial Monitor (115200 baud) and type a mood name
  (for example "love") to show it. Type "auto" to let it live on its own again.

  Library needed: "GFX Library for Arduino" by Moon On Our Nation.
*/

#include <Arduino_GFX_Library.h>

// ---------- Screen setup (pins from the GFX library's config for this board) ----------
#define PIN_BACKLIGHT 5
Arduino_DataBus *bus = new Arduino_ESP32QSPI(
    21 /* CS */, 40 /* SCK */, 46 /* D0 */, 45 /* D1 */, 42 /* D2 */, 41 /* D3 */);
Arduino_GFX *panel = new Arduino_SPD2010(bus, GFX_NOT_DEFINED /* RST */);
// We draw everything into a hidden picture first, then send it to the screen
// in one go. That keeps the animation smooth and flicker-free (uses PSRAM).
Arduino_Canvas *gfx = new Arduino_Canvas(412, 412, panel, 0, 0, 0);

// ---------- Colours (RGB565) ----------
static inline uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
const uint16_t C_BLACK = 0x0000;
const uint16_t C_EYE   = rgb(255, 255, 255);  // white eyes
const uint16_t C_GLOW1 = rgb(70, 70, 80);     // soft glow around the eyes
const uint16_t C_GLOW2 = rgb(30, 30, 36);
const uint16_t C_HEART = rgb(255, 92, 149);   // pink heart eyes
const uint16_t C_BLUSH = rgb(140, 50, 82);    // pink cheeks

// ---------- Expressions ----------
// o = how open, t = brow tilt (+angry / -sad), h = happy squint,
// s = eye size, b = blush, gx/gy = where it looks, hr = heart eyes
struct Face { float o, t, h, s, b, gx, gy, hr; };

enum Mood { HAPPY, NEUTRAL, SAD, SURPRISED, SLEEPY, ANGRY, LOVE, SHY, MOOD_COUNT };
const char *MOOD_NAMES[MOOD_COUNT] = {"happy", "neutral", "sad", "surprised", "sleepy", "angry", "love", "shy"};
const Face FACES[MOOD_COUNT] = {
  /* HAPPY     */ {1.00f,  0.00f, 0.62f, 1.00f, 0.45f, 0.0f,  0.00f, 0},
  /* NEUTRAL   */ {1.00f,  0.00f, 0.00f, 1.00f, 0.00f, 0.0f,  0.00f, 0},
  /* SAD       */ {0.80f, -0.75f, 0.00f, 0.95f, 0.00f, 0.0f,  0.45f, 0},
  /* SURPRISED */ {1.00f,  0.00f, 0.00f, 1.18f, 0.00f, 0.0f, -0.10f, 0},
  /* SLEEPY    */ {0.15f, -0.15f, 0.00f, 1.00f, 0.00f, 0.0f,  0.50f, 0},
  /* ANGRY     */ {0.85f,  0.85f, 0.00f, 1.00f, 0.00f, 0.0f,  0.00f, 0},
  /* LOVE      */ {1.00f,  0.00f, 0.00f, 1.00f, 0.85f, 0.0f,  0.00f, 1},
  /* SHY       */ {0.85f,  0.00f, 0.35f, 0.92f, 1.00f, 0.6f,  0.50f, 0},
};

Mood mood = HAPPY;
Face cur = FACES[HAPPY];
float sleepAmt = 0;   // 0 = awake, 1 = eyes fully closed in sleep
float pop = 0;        // little bounce when the mood changes

void setMood(Mood m) {
  if (m != mood) pop = 1;
  mood = m;
  Serial.printf("Mood: %s\n", MOOD_NAMES[m]);
}

// ---------- Drawing helpers ----------
// Thick curved line: we stamp small circles along a curve
void thickCurve(float x0, float y0, float cx, float cy, float x1, float y1, int r, uint16_t col) {
  for (int i = 0; i <= 16; i++) {
    float t = i / 16.0f, u = 1 - t;
    float x = u * u * x0 + 2 * u * t * cx + t * t * x1;
    float y = u * u * y0 + 2 * u * t * cy + t * t * y1;
    gfx->fillCircle((int)x, (int)y, r, col);
  }
}

// Three curled lashes on the outer top edge of an eye
void lashes(float ex, float top, float w, int side, uint16_t col, float drop) {
  for (int i = 0; i < 3; i++) {
    float f = 0.12f + i * 0.15f;
    float bx = ex + side * w * f;
    float by = top + drop * (f + 0.3f) + (i == 2 ? w * 0.05f : 0) + 2;
    float len = 18 + i * 3, ang = -1.25f + i * 0.42f;
    float tx = bx + side * cosf(ang) * len * 1.1f, ty = by + sinf(ang) * len;
    thickCurve(bx, by, bx + side * len * 0.15f, ty + 2, tx, ty, 3, col);
  }
}

// Sleeping eye: soft closed curve with lashes hanging down
void sleepEye(float ex, float ey, float r, int side) {
  thickCurve(ex - r * 0.8f, ey, ex, ey + r * 0.6f, ex + r * 0.8f, ey, 5, C_EYE);
  for (int i = 0; i < 3; i++) {
    float f = 0.35f + i * 0.2f;
    float bx = ex + side * r * f * 0.8f, by = ey + r * 0.3f * (1 - f * f) + 2;
    float len = 14 + i * 2, tx = bx + side * (6 + i * 5), ty = by + len;
    thickCurve(bx, by, bx + side * 2, by + len * 0.7f, tx, ty, 3, C_EYE);
  }
}

void heart(float x, float y, float k, uint16_t col) {
  int r = 25 * k;
  gfx->fillCircle(x - 21 * k, y - 14 * k, r, col);
  gfx->fillCircle(x + 21 * k, y - 14 * k, r, col);
  gfx->fillTriangle(x - 44 * k, y - 4 * k, x + 44 * k, y - 4 * k, x, y + 40 * k, col);
}

// Black "eyelids" that shape the eye: tilted top lid and happy squint from below
void lids(float ex, float ey, float w, float h, int side, const Face &p) {
  float top = ey - h / 2, L = ex - w / 2 - 24, R = ex + w / 2 + 24;
  if (fabsf(p.t) > 0.01f) {
    float yi = top, yo = top;
    if (p.t > 0) yi = top + p.t * h * 0.55f; else yo = top + (-p.t) * h * 0.5f;
    bool innerIsRight = side < 0;
    float yL = innerIsRight ? yo : yi, yR = innerIsRight ? yi : yo;
    float up = top - 200;
    gfx->fillTriangle(L, yL, R, yR, R, up, C_BLACK);
    gfx->fillTriangle(L, yL, R, up, L, up, C_BLACK);
  }
  if (p.h > 0.01f) {
    gfx->fillEllipse(ex, ey + h / 2 + h * 0.08f, w * 0.6f, p.h * h * 0.95f, C_BLACK);
  }
}

// ---------- Blink + look-around state ----------
uint32_t nextBlink = 1500, blinkStart = 0;
bool blinking = false, doubleBlink = false;
float gx = 0, gy = 0, tgx = 0, tgy = 0;
uint32_t nextLook = 0;

float rnd(float a, float b) { return a + (b - a) * (random(10000) / 10000.0f); }

// ---------- The robot's little brain ----------
bool manual = false;            // true when you picked a mood in the Serial Monitor
uint32_t awakeSince = 0, moodUntil = 0, nextMoment = 8000, sleepUntil = 0;

void brain(uint32_t now) {
  if (manual) return;
  if (mood == SLEEPY) {
    if (now > sleepUntil) { setMood(SURPRISED); moodUntil = now + 1200; awakeSince = now; }
    return;
  }
  if (mood != HAPPY && now > moodUntil) { setMood(HAPPY); nextMoment = now + (uint32_t)rnd(6000, 14000); }
  if (mood == HAPPY && now - awakeSince > 90000) {      // awake 90 s -> nap for 25 s
    setMood(SLEEPY); sleepUntil = now + 25000; return;
  }
  if (mood == HAPPY && now > nextMoment) {              // a little mood moment
    const Mood pool[] = {NEUTRAL, NEUTRAL, SHY, SHY, SHY, LOVE, LOVE, SURPRISED, SURPRISED, SAD, ANGRY};
    setMood(pool[random(sizeof(pool) / sizeof(pool[0]))]);
    moodUntil = now + (uint32_t)rnd(2000, 4000);
  }
}

void readSerial(uint32_t now) {
  if (!Serial.available()) return;
  String s = Serial.readStringUntil('\n');
  s.trim(); s.toLowerCase();
  if (s == "auto") { manual = false; awakeSince = now; setMood(HAPPY); return; }
  for (int i = 0; i < MOOD_COUNT; i++) {
    if (s == MOOD_NAMES[i]) { manual = true; setMood((Mood)i); return; }
  }
  Serial.println("Type: happy, neutral, sad, surprised, sleepy, angry, love, shy, or auto");
}

// ---------- Setup + main loop ----------
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BACKLIGHT, OUTPUT);
  digitalWrite(PIN_BACKLIGHT, HIGH);
  if (!gfx->begin()) {
    Serial.println("Screen did not start. Is PSRAM enabled in Tools > PSRAM?");
  }
  gfx->fillScreen(C_BLACK);
  gfx->flush();
  randomSeed(micros() ^ analogRead(1));
  Serial.println("Robot face ready! Type a mood name, or 'auto'.");
}

uint32_t last = 0;

void loop() {
  uint32_t now = millis();
  float dt = min(0.05f, (now - last) / 1000.0f);
  last = now;

  readSerial(now);
  brain(now);

  // Smoothly move toward the target expression
  const Face &T = FACES[mood];
  float k = 1 - expf(-dt * 9);
  cur.o += (T.o - cur.o) * k;  cur.t += (T.t - cur.t) * k;  cur.h += (T.h - cur.h) * k;
  cur.s += (T.s - cur.s) * k;  cur.b += (T.b - cur.b) * k;  cur.hr = T.hr;
  sleepAmt += ((mood == SLEEPY ? 1.0f : 0.0f) - sleepAmt) * k;
  pop = max(0.0f, pop - dt * 3);

  // Blinking (sometimes a double blink)
  float blinkMul = 1;
  if (!blinking && now > nextBlink) { blinking = true; blinkStart = now; }
  if (blinking) {
    float f = (now - blinkStart) / 170.0f;
    if (f >= 1) {
      blinking = false;
      if (!doubleBlink && random(100) < 20) { doubleBlink = true; nextBlink = now + 120; }
      else { doubleBlink = false; nextBlink = now + (uint32_t)rnd(2000, 5200); }
    } else blinkMul = 1 - sinf(PI * f);
  }

  // Looking around
  if (now > nextLook) {
    tgx = random(100) < 35 ? 0 : rnd(-1, 1);
    tgy = random(100) < 50 ? 0 : rnd(-0.6f, 0.6f);
    nextLook = now + (uint32_t)rnd(1200, 3800);
  }
  float g = 1 - expf(-dt * 14);
  gx += (tgx + T.gx - gx) * g;
  gy += (tgy + T.gy - gy) * g;

  float bob = sinf(now / 700.0f) * 3;                 // gentle breathing
  float sp = 1 + sinf(pop * PI) * 0.06f;              // mood-change bounce
  Face p = cur;
  p.o = max(0.04f, cur.o * blinkMul);
  float ey = 206 + gy * 22 + bob, dx = gx * 30;

  // ---- draw the frame ----
  gfx->fillScreen(C_BLACK);

  for (int side = -1; side <= 1; side += 2) {
    float ex = 206 + side * 80 + dx;

    if (sleepAmt > 0.6f) { sleepEye(ex, ey, 50, side); continue; }

    if (p.hr > 0.5f) {                                   // heart eyes
      float hk = 1.05f * sp + sinf(now / 180.0f) * 0.05f;
      heart(ex, ey, hk, C_HEART);
      lashes(ex, ey - 35 * hk, 104 * hk, side, C_HEART, 0);
      continue;
    }

    float r = 50 * p.s * sp;                             // round eyes
    float ry = max(4.0f, r * p.o);
    gfx->fillEllipse(ex, ey, r + 10, ry + 10, C_GLOW2);  // soft glow
    gfx->fillEllipse(ex, ey, r + 5, ry + 5, C_GLOW1);
    gfx->fillEllipse(ex, ey, r, ry, C_EYE);
    lids(ex, ey, 2 * r + 20, max(8.0f, 2 * ry + 20), side, p);
    lashes(ex, ey - ry, 2 * r, side, C_EYE, p.t < 0 ? -p.t * ry : 0);
  }

  // pink cheeks
  if (p.b > 0.05f && sleepAmt < 0.6f) {
    for (int side = -1; side <= 1; side += 2)
      gfx->fillEllipse(206 + side * 118 + dx, ey + 78, 28, 14, C_BLUSH);
  }

  // floating z's while asleep
  if (sleepAmt > 0.6f) {
    gfx->setTextColor(C_EYE);
    for (int i = 0; i < 3; i++) {
      float ph = fmodf(now / 2600.0f + i / 3.0f, 1.0f);
      gfx->setTextSize(2 + (int)(ph * 3));
      gfx->setCursor(300 + ph * 34, 140 - ph * 70);
      gfx->print("z");
    }
  }

  gfx->flush();   // send the finished picture to the screen
}
