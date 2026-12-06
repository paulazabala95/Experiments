#include "Pip_Servo.h"
#include "pip_config.h"

// SG90: 50 Hz signal, 0.5 ms pulse = 0 degrees, 2.4 ms pulse = 180 degrees
#define SERVO_FREQ   50
#define SERVO_BITS   14
#define MIN_US       500
#define MAX_US       2400

enum ServoCmd : uint8_t { CMD_WAVE, CMD_TAP, CMD_MOVE };
struct ServoMsg { ServoCmd cmd; int16_t arg; };

static QueueHandle_t servo_q = NULL;

static void write_angle(int angle) {
  angle = constrain(angle, 0, 180);
  uint32_t us = MIN_US + (uint32_t)(MAX_US - MIN_US) * angle / 180;
  uint32_t duty = us * ((1UL << SERVO_BITS) - 1) / 20000UL;   // 20 ms period
  ledcWrite(SERVO_PIN, duty);
}
static void relax(void) { ledcWrite(SERVO_PIN, 0); }   // stop pulses: no buzzing while idle

static void servo_task(void *arg) {
  (void)arg;
  ServoMsg m;
  for (;;) {
    if (xQueueReceive(servo_q, &m, portMAX_DELAY) != pdTRUE) continue;
    switch (m.cmd) {
      case CMD_WAVE:
        write_angle(SERVO_UP); vTaskDelay(pdMS_TO_TICKS(300));
        for (int i = 0; i < m.arg; i++) {
          write_angle(SERVO_UP - 35); vTaskDelay(pdMS_TO_TICKS(220));
          write_angle(SERVO_UP + 25); vTaskDelay(pdMS_TO_TICKS(220));
        }
        write_angle(SERVO_REST); vTaskDelay(pdMS_TO_TICKS(400));
        relax();
        break;
      case CMD_TAP:
        for (int i = 0; i < m.arg; i++) {
          write_angle(SERVO_REST + 45); vTaskDelay(pdMS_TO_TICKS(180));
          write_angle(SERVO_REST);      vTaskDelay(pdMS_TO_TICKS(200));
        }
        relax();
        break;
      case CMD_MOVE:
        write_angle(m.arg); vTaskDelay(pdMS_TO_TICKS(500));
        relax();
        break;
    }
  }
}

void Servo_Init(void) {
  ledcAttach(SERVO_PIN, SERVO_FREQ, SERVO_BITS);   // Arduino-ESP32 core 3.x API
  write_angle(SERVO_REST);
  delay(400);
  relax();
  servo_q = xQueueCreate(4, sizeof(ServoMsg));
  xTaskCreatePinnedToCore(servo_task, "servo", 2048, NULL, 2, NULL, 0);
}

static void send(ServoCmd c, int a) {
  if (!servo_q) return;
  ServoMsg m = {c, (int16_t)a};
  xQueueSend(servo_q, &m, 0);   // drop the move if the queue is full
}
void Servo_Wave(uint8_t times) { send(CMD_WAVE, times); }
void Servo_Tap(uint8_t times)  { send(CMD_TAP, times); }
void Servo_MoveTo(int angle)   { send(CMD_MOVE, angle); }
