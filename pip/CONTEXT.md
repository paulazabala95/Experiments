# Pip — desk companion robot: project context

Handoff from a Claude chat (Nov 20 – Dec 3, 2026) to continue in Claude Code.
Owner prefers direct, short answers; ask before building when a choice is open.

## Goal
A small, cute desk companion robot ("Pip") with an animated face on a round touch screen,
one waving arm, and connections to n8n for useful/creative tasks. Started as a desk companion
(no walking). Later projects: balcony bird-song station.

## Hardware (bought / planned)
| Part | Status | Notes |
|---|---|---|
| Waveshare **ESP32-S3-Touch-LCD-1.46B** | arrived (about €36) | 1.46" round 412×412 IPS, SPD2010 display+touch (QSPI), onboard speaker + mic + amp (PCM5101 audio), QMI8658 IMU, PCF85063 RTC, TCA9554 IO expander, 16MB flash, 8MB PSRAM, 20-pin GPIO header, MX1.25 LiPo header with charging. The listing also says "with Cover": **check SKU on the box** (29564 no glass / 29565 glass / 33837 wider glass) |
| **SG90 micro servo** | ordered | right arm only; left arm is fixed |
| Male-to-female Dupont jumper wires | to buy | servo plug is female, header pins are male |
| USB-C **data** cable | to check | |
| Glue (superglue/hot glue), small Phillips screwdriver | to buy | |
| Optional 3.7V LiPo with **MX1.25** plug, 500–1000 mAh | optional | for wireless use; charges via USB-C |
| Separate speaker (QUARKZMAN PH2.0) | **dropped** | board has its own speaker |

Power: USB-C cable routed through neck and out the back of the body.

## 3D-printed body (printed by a friend)
- Folder `body/`: `robot.scad` (OpenSCAD source, parametric) + 8 STLs + `README_printing.txt`.
- Final design (v3): **rounded-square head**, pear-shaped body with heart on chest, small feet, antenna nubs.
- Colours: **pastel pink matte PLA** for head_front, head_back, face_plate, body (feet included), base.
  **Sage green** for antennas, arm (servo), arm_fixed (left, peg glued). No patterns.
- Rejected: round head (`robot_round.scad` kept for reference), pink+purple combo, separate green feet.
- Key params: `board_d = 47` mm (**unverified estimate, measure the board**), `board_t = 15`,
  `window_d = 38` (active area ~37 mm). Head 70×56×64 mm, split front/back with locating lip.
  Servo window on right side of body, peg hole left side, neck tube Ø15 for cable.
- First print came out in **yellow PLA with teal** arms/antennas (not pink yet). Next: face plate fit test with the real board.
- Design is original "in the spirit of" Eilik-style desk robots; do not copy commercial designs.

## Firmware (folder `firmware/Pip/`)
Arduino sketch built on Waveshare's `LVGL_Arduino` demo (repo: github.com/waveshareteam/ESP32-S3-Touch-LCD-1.46).
Waveshare driver files are copied unchanged; Pip code:
- `Pip.ino`: behaviour. Tap → happy + wave; long press → love + "Hello you!"; shake (IMU, |g−1|>0.7) → surprised;
  5 min idle → sleepy; reactions return to neutral after `MOOD_HOLD_MS`; shows `pip.local` + IP once on Wi-Fi.
- `Pip_Face.*`: LVGL 8.3 face, **redesigned 6 Dec**: round white eyes with eyelashes in every mood, drawn into a full-screen
  `lv_canvas` (PSRAM) at ~30 fps so moods blend smoothly. Moods: happy (home face), neutral, love (pink heart eyes + lashes),
  sleepy (closed curved eyes + floating z's), surprised, sad, thinking, angry, shy. Random (double) blinks, glances, breathing,
  speech bubble (`Face_Say`), touch callbacks. Design source: `robot-face/preview.html`.
- Behaviour change: tap → quick surprised + wave, then back to happy; reactions return to **happy**; sleeps after 5 min on happy.
- `Pip_Servo.*`: SG90 via `ledcAttach` (Arduino-ESP32 core 3.x), FreeRTOS task + queue: wave, tap, move; relaxes after moves.
- `Pip_Net.*`: Wi-Fi STA, mDNS `pip.local`, WebServer `/` (test links) and `/do?mood=&say=&wave=&tap=` (GET or JSON POST),
  optional n8n polling task (`N8N_POLL_URL`, every 30 s, expects `{"mood":"happy","say":"...","wave":true}`).
- `pip_config.h`: Wi-Fi, hostname, n8n URL, `SERVO_PIN` (default 13; candidates 1, 3, 12, 13 — not used by drivers;
  **confirm against header silkscreen**), servo angles, timings.
- `README.md`: setup steps (Arduino IDE 2, esp32 core 3.1+, Waveshare lvgl + audio libs, board settings:
  ESP32S3 Dev Module, USB CDC On Boot enabled, 16MB QIO 120MHz, partition "ESP SR 16M (3MB APP/7MB SPIFFS/2.9MB MODEL)",
  OPI PSRAM, events core 0 / Arduino core 1).

**Verification status**
- New `Pip_Face.cpp` passes a compile-only check (g++ -fsyntax-only, -Wall -Wextra, no warnings) against Waveshare's LVGL 8.3 + lv_conf; not yet run on the board. `pip_faces_preview.png` shows the OLD face.
- ESP32-specific code (Wi-Fi, WebServer, HTTPClient, ledc servo, .ino wiring) **has not been compiled** — expect possible small fixes on first build.
- MIC/Audio/SD init from the demo are intentionally not called yet (sound is a later step).

## n8n integration
- Self-hosted / local n8n: HTTP Request node → `http://pip.local/do?...` (or the IP).
- n8n Cloud: Webhook (GET) → logic → Respond to Webhook JSON; Pip polls it.
- **Nod** (n8n Labs personal agent, released Nov 10 2026, research preview): can run n8n workflows, so Nod → n8n workflow → Pip
  works for "task done" waves, "busy" face, scheduled briefs. No documented hook for "waiting for approval"; Nod only accepts the owner's
  own messages, so Pip can't give Nod tasks. Docs: nod.n8n.io.

## Use-case ideas discussed (not built yet)
Pomodoro buddy, meeting heads-up (Google Calendar → arm tap), end-of-day reflection to Notion, bird of the day (eBird API),
sighting log by voice, bird song quiz, weather face, celebration mode (renewal closed / new subscriber), hydration nudge,
inbox pulse, daily three priorities, transit check, Dutch word of the day, long-distance hello via Telegram.

## Next project: balcony bird station (chosen: microphone version)
Raspberry Pi 4/5 (or 3B+) + USB mic with foam windscreen on a USB extension (Pi stays inside), running **BirdNET-Go**
(species names in 30+ languages; alert rules → webhook/MQTT/Telegram). Webhook → n8n → Pip shows "🎶 Blackbird on the balcony!"
and logs to a bird journal. A friend could print a pink/sage rain hood for the mic. Pi not bought yet.

## Open items
1. Board arrival: measure diameter, check SKU, find 5V and free GPIO on header.
2. First compile/upload of `firmware/Pip`; fix any build errors.
3. Wire servo, tune `SERVO_REST` / `SERVO_UP`.
4. Pick first n8n skills.
5. Optional: second servo for head nod (would need neck redesign); LiPo battery; sounds via onboard speaker.
