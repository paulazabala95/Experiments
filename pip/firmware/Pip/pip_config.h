#pragma once
// ======== Pip settings: fill these in before uploading ========

// Your home Wi-Fi (2.4 GHz).
// Put your real Wi-Fi name and password in a file called pip_secrets.h next to this one
// (copy pip_secrets.example.h and rename it). That file is never uploaded to GitHub.
#if __has_include("pip_secrets.h")
  #include "pip_secrets.h"
#else
  #define WIFI_SSID      "your-wifi-name"
  #define WIFI_PASSWORD  "your-wifi-password"
#endif

// Pip's name on your network: open http://pip.local in a browser
#define PIP_HOSTNAME   "pip"

// Optional: an n8n webhook Pip checks for news every POLL_SECONDS.
// Leave empty ("") to switch polling off.
// The webhook should answer with JSON like:
//   {"mood":"happy","say":"Blackbird on the balcony!","wave":true}
#define N8N_POLL_URL   ""
#define POLL_SECONDS   30

// Servo signal pin (orange wire). Use a free pin printed next to the header,
// for example 1, 3, 12 or 13. These are not used by the screen, sound or SD card.
#define SERVO_PIN      13
#define SERVO_REST     20    // arm resting angle (degrees)
#define SERVO_UP       120   // arm raised angle

// Behaviour timings
#define MOOD_HOLD_MS     4000    // how long a reaction lasts before Pip goes back to neutral
#define SLEEP_AFTER_MS   300000  // no touch for 5 minutes -> sleepy
