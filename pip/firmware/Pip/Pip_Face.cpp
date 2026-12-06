// Pip's face (LVGL 8.3): round white eyes with eyelashes.
// Drawn into a full-screen LVGL canvas ~30 times a second, so expressions can
// melt smoothly into each other. The speech bubble is a normal LVGL label on top.
// Everything here runs in the LVGL thread (loop()).
#include <Arduino.h>
#include "Pip_Face.h"
#include <esp_heap_caps.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

// ---------- look & feel (change freely) ----------
#define EYE_RGB     255, 255, 255   // white eyes
#define GLOW1_RGB    70,  70,  80   // soft glow around the eyes
#define GLOW2_RGB    30,  30,  36
#define HEART_RGB   255,  92, 149   // pink heart eyes
#define BLUSH_RGB   140,  50,  82   // pink cheeks
#define FRAME_MS     33             // redraw every 33 ms (~30 fps)

#define W 412
#define H 412
#define CX 206
#define EYE_DX 80                   // distance of each eye from the centre
#define EYE_R  50                   // eye radius

#if LV_FONT_MONTSERRAT_28
  #define PIP_FONT (&lv_font_montserrat_28)
#elif LV_FONT_MONTSERRAT_16
  #define PIP_FONT (&lv_font_montserrat_16)
#else
  #define PIP_FONT LV_FONT_DEFAULT
#endif

// ---------- expressions ----------
// o = how open, t = brow tilt (+angry / -sad), h = happy squint, s = size,
// b = blush, gx/gy = where it looks, hr = heart eyes, sl = asleep (closed curves)
struct Face { float o, t, h, s, b, gx, gy, hr, sl; };
static const Face FACES[MOOD_COUNT] = {
  /* neutral   */ {1.00f,  0.00f, 0.00f, 1.00f, 0.00f, 0.00f,  0.00f, 0, 0},
  /* happy     */ {1.00f,  0.00f, 0.62f, 1.00f, 0.45f, 0.00f,  0.00f, 0, 0},
  /* love      */ {1.00f,  0.00f, 0.00f, 1.00f, 0.85f, 0.00f,  0.00f, 1, 0},
  /* sleepy    */ {0.15f, -0.15f, 0.00f, 1.00f, 0.00f, 0.00f,  0.50f, 0, 1},
  /* surprised */ {1.00f,  0.00f, 0.00f, 1.18f, 0.00f, 0.00f, -0.10f, 0, 0},
  /* sad       */ {0.80f, -0.75f, 0.00f, 0.95f, 0.00f, 0.00f,  0.45f, 0, 0},
  /* thinking  */ {0.90f,  0.00f, 0.15f, 0.95f, 0.00f, 0.55f, -0.55f, 0, 0},
  /* angry     */ {0.85f,  0.85f, 0.00f, 1.00f, 0.00f, 0.00f,  0.00f, 0, 0},
  /* shy       */ {0.85f,  0.00f, 0.35f, 0.92f, 1.00f, 0.60f,  0.50f, 0, 0},
};
static const char *MOOD_NAMES[MOOD_COUNT] = {
  "neutral", "happy", "love", "sleepy", "surprised", "sad", "thinking", "angry", "shy"
};

// ---------- state ----------
static lv_obj_t   *canvas;
static lv_color_t *fb;              // canvas pixels (in PSRAM)
static lv_obj_t   *bubble;
static lv_timer_t *bubble_timer = NULL;
static FaceTouchCb tap_cb = NULL, long_cb = NULL;
static lv_color_t  C_BLACK, C_EYE, C_GLOW1, C_GLOW2, C_HEART, C_BLUSH;

static PipMood cur_mood = MOOD_NEUTRAL;
static Face    cur = FACES[MOOD_NEUTRAL];
static float   pop = 0;                          // little bounce on mood change
static uint32_t last_ms = 0, next_blink = 2000, blink_start = 0, next_look = 0, look_hold_until = 0;
static bool    blinking = false, double_blink = false;
static float   gx = 0, gy = 0, tgx = 0, tgy = 0;

static float rnd(float a, float b) { return a + (b - a) * (rand() % 10000) / 10000.0f; }

// ---------- tiny drawing kit (writes straight into the canvas buffer) ----------
static inline void hline(int x0, int x1, int y, lv_color_t c) {
  if (y < 0 || y >= H) return;
  if (x0 > x1) { int t = x0; x0 = x1; x1 = t; }
  if (x1 < 0 || x0 >= W) return;
  if (x0 < 0) x0 = 0;
  if (x1 >= W) x1 = W - 1;
  lv_color_t *p = fb + y * W + x0;
  for (int x = x0; x <= x1; x++) *p++ = c;
}
static void fill_ellipse(float cx, float cy, float rx, float ry, lv_color_t c) {
  if (rx < 1 || ry < 1) return;
  for (int y = (int)(cy - ry); y <= (int)(cy + ry); y++) {
    float d = (y - cy) / ry;
    if (d < -1 || d > 1) continue;
    float half = rx * sqrtf(1 - d * d);
    hline((int)(cx - half), (int)(cx + half), y, c);
  }
}
static void fill_circle(float cx, float cy, float r, lv_color_t c) { fill_ellipse(cx, cy, r, r, c); }
static void fill_tri(float x0, float y0, float x1, float y1, float x2, float y2, lv_color_t c) {
  // sort by y, then fill scanlines between the edges
  if (y0 > y1) { float t; t = y0; y0 = y1; y1 = t; t = x0; x0 = x1; x1 = t; }
  if (y1 > y2) { float t; t = y1; y1 = y2; y2 = t; t = x1; x1 = x2; x2 = t; }
  if (y0 > y1) { float t; t = y0; y0 = y1; y1 = t; t = x0; x0 = x1; x1 = t; }
  if (y2 - y0 < 0.5f) return;
  int ya = (int)ceilf(y0), yb = (int)floorf(y2);
  if (ya < 0) ya = 0;
  if (yb >= H) yb = H - 1;
  for (int y = ya; y <= yb; y++) {
    float xa = x0 + (x2 - x0) * (y - y0) / (y2 - y0);
    float xb = (y < y1) ? (y1 - y0 > 0 ? x0 + (x1 - x0) * (y - y0) / (y1 - y0) : x1)
                        : (y2 - y1 > 0 ? x1 + (x2 - x1) * (y - y1) / (y2 - y1) : x1);
    hline((int)xa, (int)xb, y, c);
  }
}
// thick curve: stamp small circles along a quadratic curve
static void thick_curve(float x0, float y0, float cx, float cy, float x1, float y1, float r, lv_color_t c) {
  for (int i = 0; i <= 16; i++) {
    float t = i / 16.0f, u = 1 - t;
    fill_circle(u * u * x0 + 2 * u * t * cx + t * t * x1, u * u * y0 + 2 * u * t * cy + t * t * y1, r, c);
  }
}
static void thick_line(float x0, float y0, float x1, float y1, float r, lv_color_t c) {
  thick_curve(x0, y0, (x0 + x1) / 2, (y0 + y1) / 2, x1, y1, r, c);
}

// ---------- face parts ----------
// three curled lashes on the outer top edge of an eye
static void lashes(float ex, float top, float w, int side, lv_color_t c, float drop) {
  for (int i = 0; i < 3; i++) {
    float f = 0.12f + i * 0.15f;
    float bx = ex + side * w * f;
    float by = top + drop * (f + 0.3f) + (i == 2 ? w * 0.05f : 0) + 2;
    float len = 18 + i * 3, ang = -1.25f + i * 0.42f;
    float tx = bx + side * cosf(ang) * len * 1.1f, ty = by + sinf(ang) * len;
    thick_curve(bx, by, bx + side * len * 0.15f, ty + 2, tx, ty, 3, c);
  }
}
// sleeping eye: soft closed curve with lashes hanging down
static void sleep_eye(float ex, float ey, float r, int side) {
  thick_curve(ex - r * 0.8f, ey, ex, ey + r * 0.6f, ex + r * 0.8f, ey, 5, C_EYE);
  for (int i = 0; i < 3; i++) {
    float f = 0.35f + i * 0.2f;
    float bx = ex + side * r * f * 0.8f, by = ey + r * 0.3f * (1 - f * f) + 2;
    float len = 14 + i * 2;
    thick_curve(bx, by, bx + side * 2, by + len * 0.7f, bx + side * (6 + i * 5), by + len, 3, C_EYE);
  }
}
static void heart(float x, float y, float k, lv_color_t c) {
  fill_circle(x - 21 * k, y - 14 * k, 25 * k, c);
  fill_circle(x + 21 * k, y - 14 * k, 25 * k, c);
  fill_tri(x - 44 * k, y - 4 * k, x + 44 * k, y - 4 * k, x, y + 40 * k, c);
}
// black "eyelids" that shape the eye: tilted top lid and happy squint from below
static void lids(float ex, float ey, float w, float h, int side, const Face &p) {
  float top = ey - h / 2, L = ex - w / 2 - 24, R = ex + w / 2 + 24;
  if (fabsf(p.t) > 0.01f) {
    float yi = top, yo = top;
    if (p.t > 0) yi = top + p.t * h * 0.55f; else yo = top + (-p.t) * h * 0.5f;
    bool inner_is_right = side < 0;
    float yL = inner_is_right ? yo : yi, yR = inner_is_right ? yi : yo, up = top - 200;
    fill_tri(L, yL, R, yR, R, up, C_BLACK);
    fill_tri(L, yL, R, up, L, up, C_BLACK);
  }
  if (p.h > 0.01f) fill_ellipse(ex, ey + h / 2 + h * 0.08f, w * 0.6f, p.h * h * 0.95f, C_BLACK);
}
// a little "z" made of three strokes
static void draw_z(float x, float y, float s) {
  thick_line(x, y, x + s, y, 2.5f, C_EYE);
  thick_line(x + s, y, x, y + s, 2.5f, C_EYE);
  thick_line(x, y + s, x + s, y + s, 2.5f, C_EYE);
}

// ---------- one animation frame ----------
static void frame_cb(lv_timer_t *t) {
  (void)t;
  uint32_t now = lv_tick_get();
  float dt = (now - last_ms) / 1000.0f;
  if (dt > 0.05f) dt = 0.05f;
  last_ms = now;

  // melt toward the target expression
  const Face &T = FACES[cur_mood];
  float k = 1 - expf(-dt * 9);
  cur.o += (T.o - cur.o) * k;  cur.t += (T.t - cur.t) * k;  cur.h += (T.h - cur.h) * k;
  cur.s += (T.s - cur.s) * k;  cur.b += (T.b - cur.b) * k;  cur.sl += (T.sl - cur.sl) * k;
  cur.hr = T.hr;
  pop -= dt * 3; if (pop < 0) pop = 0;

  // blinking (sometimes twice)
  float blink_mul = 1;
  if (!blinking && now > next_blink) { blinking = true; blink_start = now; }
  if (blinking) {
    float f = (now - blink_start) / 170.0f;
    if (f >= 1) {
      blinking = false;
      if (!double_blink && rand() % 100 < 20) { double_blink = true; next_blink = now + 120; }
      else { double_blink = false; next_blink = now + (uint32_t)rnd(2000, 5200); }
    } else blink_mul = 1 - sinf(M_PI * f);
  }

  // looking around (unless someone called Face_LookAt)
  if (now > look_hold_until && now > next_look) {
    tgx = (rand() % 100 < 35) ? 0 : rnd(-1, 1);
    tgy = (rand() % 100 < 50) ? 0 : rnd(-0.6f, 0.6f);
    next_look = now + (uint32_t)rnd(1200, 3800);
  }
  float g = 1 - expf(-dt * 14);
  gx += (tgx + T.gx - gx) * g;
  gy += (tgy + T.gy - gy) * g;

  float bob = sinf(now / 700.0f) * 3;                // gentle breathing
  float sp  = 1 + sinf(pop * M_PI) * 0.06f;          // mood-change bounce
  Face p = cur;
  p.o = cur.o * blink_mul; if (p.o < 0.04f) p.o = 0.04f;
  float ey = 206 + gy * 22 + bob, dx = gx * 30;

  // ---- draw ----
  memset(fb, 0, W * H * sizeof(lv_color_t));         // black
  for (int side = -1; side <= 1; side += 2) {
    float ex = CX + side * EYE_DX + dx;
    if (p.sl > 0.6f) { sleep_eye(ex, ey, EYE_R, side); continue; }
    if (p.hr > 0.5f) {
      float hk = 1.05f * sp + sinf(now / 180.0f) * 0.05f;
      heart(ex, ey, hk, C_HEART);
      lashes(ex, ey - 35 * hk, 104 * hk, side, C_HEART, 0);
      continue;
    }
    float r = EYE_R * p.s * sp;
    float ry = r * p.o; if (ry < 4) ry = 4;
    fill_ellipse(ex, ey, r + 10, ry + 10, C_GLOW2);    // soft glow
    fill_ellipse(ex, ey, r + 5, ry + 5, C_GLOW1);
    fill_ellipse(ex, ey, r, ry, C_EYE);
    float lh = 2 * ry + 20; if (lh < 8) lh = 8;
    lids(ex, ey, 2 * r + 20, lh, side, p);
    lashes(ex, ey - ry, 2 * r, side, C_EYE, p.t < 0 ? -p.t * ry : 0);
  }
  if (p.b > 0.05f && p.sl < 0.6f)
    for (int side = -1; side <= 1; side += 2) fill_ellipse(CX + side * 118 + dx, ey + 78, 28, 14, C_BLUSH);
  if (p.sl > 0.6f)
    for (int i = 0; i < 3; i++) {
      float ph = fmodf(now / 2600.0f + i / 3.0f, 1.0f);
      if (ph > 0.08f && ph < 0.92f) draw_z(300 + ph * 34, 140 - ph * 70, 10 + ph * 14);
    }

  lv_obj_invalidate(canvas);
}

// ---------- touch ----------
static void screen_event_cb(lv_event_t *e) {
  lv_event_code_t code = lv_event_get_code(e);
  static bool long_fired = false;
  if (code == LV_EVENT_PRESSED) long_fired = false;
  else if (code == LV_EVENT_LONG_PRESSED) { long_fired = true; if (long_cb) long_cb(); }
  else if (code == LV_EVENT_CLICKED && !long_fired) { if (tap_cb) tap_cb(); }
}
void Face_OnTap(FaceTouchCb cb)       { tap_cb = cb; }
void Face_OnLongPress(FaceTouchCb cb) { long_cb = cb; }

// ---------- public ----------
void Face_Init(void) {
  C_BLACK = lv_color_make(0, 0, 0);
  C_EYE   = lv_color_make(EYE_RGB);
  C_GLOW1 = lv_color_make(GLOW1_RGB);
  C_GLOW2 = lv_color_make(GLOW2_RGB);
  C_HEART = lv_color_make(HEART_RGB);
  C_BLUSH = lv_color_make(BLUSH_RGB);

  lv_obj_t *scr = lv_scr_act();
  lv_obj_clean(scr);
  lv_obj_set_style_bg_color(scr, C_BLACK, 0);
  lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
  lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_add_event_cb(scr, screen_event_cb, LV_EVENT_ALL, NULL);

  fb = (lv_color_t *)heap_caps_malloc(LV_CANVAS_BUF_SIZE_TRUE_COLOR(W, H), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!fb) {                                       // no PSRAM? show why
    lv_obj_t *l = lv_label_create(scr);
    lv_label_set_text(l, "No PSRAM:\nTools > PSRAM > OPI PSRAM");
    lv_obj_set_style_text_color(l, lv_color_white(), 0);
    lv_obj_center(l);
    return;
  }
  canvas = lv_canvas_create(scr);
  lv_canvas_set_buffer(canvas, fb, W, H, LV_IMG_CF_TRUE_COLOR);
  lv_obj_clear_flag(canvas, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_center(canvas);
  memset(fb, 0, W * H * sizeof(lv_color_t));

  bubble = lv_label_create(scr);
  lv_obj_clear_flag(bubble, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_width(bubble, 300);
  lv_label_set_long_mode(bubble, LV_LABEL_LONG_WRAP);
  lv_obj_set_style_text_align(bubble, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_style_text_color(bubble, lv_color_white(), 0);
  lv_obj_set_style_text_font(bubble, PIP_FONT, 0);
  lv_obj_set_style_bg_color(bubble, lv_color_hex(0x262626), 0);
  lv_obj_set_style_bg_opa(bubble, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(bubble, 22, 0);
  lv_obj_set_style_pad_ver(bubble, 10, 0);
  lv_obj_set_style_pad_hor(bubble, 16, 0);
  lv_obj_align(bubble, LV_ALIGN_CENTER, 0, 128);
  lv_obj_add_flag(bubble, LV_OBJ_FLAG_HIDDEN);

  srand(esp_random());
  last_ms = lv_tick_get();
  lv_timer_create(frame_cb, FRAME_MS, NULL);
}

void Face_SetMood(PipMood mood) {
  if (mood >= MOOD_COUNT) mood = MOOD_NEUTRAL;
  if (mood != cur_mood) pop = 1;
  cur_mood = mood;
  look_hold_until = 0;                             // go back to looking around
}
PipMood Face_GetMood(void) { return cur_mood; }

void Face_Blink(void) {
  if (!blinking) { blinking = true; blink_start = lv_tick_get(); }
}
void Face_LookAt(int dx, int dy) {                 // pixels, about -40..40
  tgx = dx / 30.0f;
  tgy = dy / 22.0f;
  look_hold_until = lv_tick_get() + 2500;
}

static void bubble_hide_cb(lv_timer_t *t) {
  (void)t;
  lv_obj_add_flag(bubble, LV_OBJ_FLAG_HIDDEN);
  bubble_timer = NULL;
}
void Face_Say(const char *text, uint32_t ms) {
  if (!bubble) return;
  if (bubble_timer) { lv_timer_del(bubble_timer); bubble_timer = NULL; }
  if (!text || !*text) { lv_obj_add_flag(bubble, LV_OBJ_FLAG_HIDDEN); return; }
  lv_label_set_text(bubble, text);
  lv_obj_clear_flag(bubble, LV_OBJ_FLAG_HIDDEN);
  if (ms > 0) {
    bubble_timer = lv_timer_create(bubble_hide_cb, ms, NULL);
    lv_timer_set_repeat_count(bubble_timer, 1);
  }
}

const char *Face_MoodName(PipMood mood) {
  return (mood < MOOD_COUNT) ? MOOD_NAMES[mood] : "neutral";
}
PipMood Face_MoodFromName(const char *name) {
  if (!name) return MOOD_NEUTRAL;
  for (int i = 0; i < MOOD_COUNT; i++)
    if (strcmp(name, MOOD_NAMES[i]) == 0) return (PipMood)i;
  return MOOD_NEUTRAL;
}
