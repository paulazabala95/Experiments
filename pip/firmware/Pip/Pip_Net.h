#pragma once
// Wi-Fi, a small web server (so n8n can send Pip commands) and optional n8n polling.
#include <Arduino.h>

// One command for Pip. Both the web server and the n8n poller produce these.
struct PipCommand {
  String mood;     // "happy", "love", "sleepy", "surprised", "sad", "thinking", "neutral" or ""
  String say;      // text for the speech bubble, or ""
  bool   wave = false;
  bool   tap  = false;
};

typedef void (*PipCommandHandler)(const PipCommand &cmd);

void   Net_Init(PipCommandHandler handler);  // connect Wi-Fi, start web server + poller
void   Net_Loop(void);                        // call from loop(): serves web requests, delivers polled commands
bool   Net_Connected(void);
String Net_IP(void);
