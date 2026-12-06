#pragma once
// Pip's right arm (SG90 servo). Moves run in their own task, so the face keeps animating.
#include <Arduino.h>

void Servo_Init(void);
void Servo_Wave(uint8_t times = 3);   // wave hello
void Servo_Tap(uint8_t times = 2);    // tap the desk to get attention
void Servo_MoveTo(int angle);         // go to an angle (0..180) and stay
