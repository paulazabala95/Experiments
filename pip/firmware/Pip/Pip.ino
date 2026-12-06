/*  Pip — desk companion robot
 *  Board: Waveshare ESP32-S3-Touch-LCD-1.46B
 *  Built on Waveshare's LVGL_Arduino demo: their driver files stay untouched,
 *  Pip's own code lives in Pip_Face, Pip_Servo, Pip_Net and this file.
 *  Settings (Wi-Fi, servo pin, n8n URL) are in pip_config.h
 */
#include "Display_SPD2010.h"
#include "RTC_PCF85063.h"
#include "Gyro_QMI8658.h"
#include "LVGL_Driver.h"
#include "PWR_Key.h"
#include "BAT_Driver.h"

#include "pip_config.h"
#include "Pip_Face.h"
#include "Pip_Servo.h"
#include "Pip_Net.h"

static uint32_t mood_until = 0;     // when the current reaction ends (0 = stay)
static uint32_t last_touch = 0;     // last time someone interacted with Pip
static uint32_t last_shake = 0;
static bool     said_ip    = false;

// ---------------- behaviour ----------------
static void react(PipMood m, uint32_t hold_ms) {
  Face_SetMood(m);
  mood_until = hold_ms ? millis() + hold_ms : 0;
}

static void on_tap(void) {                 // tap the screen: a little "oh!", then a happy wave
  last_touch = millis();
  react(MOOD_SURPRISED, 700);
  Servo_Wave(2);
}

static void on_long_press(void) {          // hold your finger on the screen
  last_touch = millis();
  react(MOOD_LOVE, MOOD_HOLD_MS);
  Face_Say("Hello you!", 3000);
}

static void on_command(const PipCommand &c) {   // from n8n (web server or polling)
  last_touch = millis();
  if (c.mood.length()) {
    PipMood m = Face_MoodFromName(c.mood.c_str());
    react(m, (m == MOOD_SLEEPY) ? 0 : MOOD_HOLD_MS * 2);
  }
  if (c.say.length()) Face_Say(c.say.c_str(), 6000);
  if (c.wave) Servo_Wave(3);
  if (c.tap)  Servo_Tap(2);
}

static void check_shake(void) {            // pick Pip up or shake it
  float g = sqrtf(Accel.x * Accel.x + Accel.y * Accel.y + Accel.z * Accel.z);
  if (fabsf(g - 1.0f) > 0.7f && millis() - last_shake > 3000) {
    last_shake = millis();
    last_touch = millis();
    react(MOOD_SURPRISED, 2500);
    Face_Say("Whoa!", 1500);
  }
}

static void check_timers(void) {
  uint32_t now = millis();
  if (mood_until && (int32_t)(now - mood_until) > 0) {   // reaction finished
    mood_until = 0;
    Face_SetMood(MOOD_HAPPY);                              // happy is Pip's home face
  }
  if (Face_GetMood() == MOOD_HAPPY && !mood_until && now - last_touch > SLEEP_AFTER_MS) {
    react(MOOD_SLEEPY, 0);                                 // dozes off until touched
  }
  if (!said_ip && Net_Connected()) {                       // show the address once
    said_ip = true;
    String msg = String(PIP_HOSTNAME) + ".local\n" + Net_IP();
    Face_Say(msg.c_str(), 6000);
  }
}

// ---------------- board drivers (from Waveshare's demo) ----------------
static void Driver_Loop(void *parameter) {
  while (1) {
    PWR_Loop();
    QMI8658_Loop();
    PCF85063_Loop();
    BAT_Get_Volts();
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

static void Driver_Init(void) {
  PWR_Init();
  BAT_Init();
  I2C_Init();
  TCA9554PWR_Init(0x00);
  Backlight_Init();
  Set_Backlight(70);       // 0..100
  PCF85063_Init();
  QMI8658_Init();
}

// ---------------- setup & loop ----------------
void setup() {
  Serial.begin(115200);
  Driver_Init();
  LCD_Init();
  Lvgl_Init();

  Face_Init();
  Face_OnTap(on_tap);
  Face_OnLongPress(on_long_press);

  Servo_Init();
  Net_Init(on_command);

  xTaskCreatePinnedToCore(Driver_Loop, "drivers", 4096, NULL, 3, NULL, 0);

  last_touch = millis();
  react(MOOD_HAPPY, 3000);
  Face_Say("Hi! I'm Pip", 3000);
  Servo_Wave(2);
}

void loop() {
  Lvgl_Loop();        // draws the face and handles touch
  Net_Loop();         // web requests + n8n news
  check_shake();
  check_timers();
  vTaskDelay(pdMS_TO_TICKS(5));
}
