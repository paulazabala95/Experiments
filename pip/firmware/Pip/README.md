# Pip firmware: getting started

## 1. Install the tools (once)
1. Install **Arduino IDE 2** (arduino.cc/en/software).
2. File → Preferences → *Additional boards manager URLs*:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. Tools → Board → Boards Manager → search **esp32** (by Espressif) → install version **3.1.x or newer**.
4. Download Waveshare's example package for the board:
   `github.com/waveshareteam/ESP32-S3-Touch-LCD-1.46` → Code → Download ZIP.
   Copy the two folders from `examples/arduino/libraries/` (**lvgl** and **ESP32-audioI2S-master**)
   into your Arduino libraries folder (Documents/Arduino/libraries). Use these copies: they hold the
   right LVGL version (8.3) and its settings.

## 2. Test the board with Waveshare's demo first
Open `examples/arduino/examples/LVGL_Arduino/LVGL_Arduino.ino`, set the board options below, upload.
If the demo screen appears, the board, cable and settings all work.

**Tools menu settings**
- Board: ESP32S3 Dev Module
- USB CDC On Boot: Enabled
- Flash Size: 16MB (128Mb)
- Flash Mode: QIO 120MHz
- Partition Scheme: ESP SR 16M (3MB APP/7MB SPIFFS/2.9MB MODEL)
- PSRAM: OPI PSRAM
- Events Run On: Core 0 · Arduino Runs On: Core 1

## 3. Upload Pip
1. Open `Pip/Pip.ino` (this folder). Keep all files together in the `Pip` folder.
2. Make a copy of `pip_secrets.example.h` in the same folder, rename it to `pip_secrets.h`, and fill in your Wi-Fi name and password there. (It never goes to GitHub.)
3. Upload (→ arrow). Pip says "Hi! I'm Pip", waves and shows its address (pip.local + IP).

## 4. Try it
- **Tap** the screen → a little surprised "oh!" + wave, then back to happy
- **Hold** your finger on it → pink heart eyes with lashes and blush
- **Shake / pick up** → surprised
- **Leave it alone 5 min** → falls asleep (closed curved eyes, floating z's); tap to wake
- On your phone or laptop (same Wi-Fi), open **http://pip.local** and tap the links,
  or call `http://pip.local/do?mood=happy&say=Hello&wave=1`

## 5. Connect n8n
**n8n on your own computer / network:** add an *HTTP Request* node:
`GET http://pip.local/do?mood=happy&say=Renewal closed!&wave=1`
(if pip.local doesn't resolve, use the IP Pip shows at start-up)

**n8n Cloud** can't reach your home network, so Pip asks n8n instead:
1. Make a workflow: *Webhook* (GET) → your logic → *Respond to Webhook* with JSON:
   `{"mood":"happy","say":"Meeting in 5 min","tap":true}`
   Return `{}` when there's nothing new.
2. Put the webhook's production URL in `N8N_POLL_URL` in `pip_config.h`. Pip checks every 30 s.

Moods: `happy` (home face), `neutral, love, sleepy, surprised, sad, thinking, angry, shy`
Actions: `say` (text), `wave` (true), `tap` (true)

## 6. The arm (servo)
Wires: brown → GND, red → 5V (or 3V3), orange → a free GPIO on the header.
Set that pin as `SERVO_PIN` in `pip_config.h` (default 13; 1, 3 and 12 are also free).
Adjust `SERVO_REST` / `SERVO_UP` if the arm sits at the wrong angle.

## Files
| File | What it does |
|---|---|
| `Pip.ino` | Pip's behaviour: reactions to touch, shake, n8n, sleep timer |
| `Pip_Face.*` | Round white eyes with lashes, 9 expressions, blinking, glancing, speech bubble |
| `Pip_Servo.*` | Arm moves (wave, tap) in the background |
| `Pip_Net.*` | Wi-Fi, web server (`/do`), n8n polling |
| `pip_config.h` | Your settings |
| everything else | Waveshare's board drivers (unchanged) |

## Ideas for your first changes
- Eye colour: `EYE_RGB` at the top of `Pip_Face.cpp` (e.g. `95, 243, 255` for cyan)
- New expression: add a name to `PipMood` (Pip_Face.h) and a row to `FACES` + `MOOD_NAMES` (Pip_Face.cpp)
- Bigger text: set `LV_FONT_MONTSERRAT_28` to `1` in `libraries/lvgl/src/lv_conf.h`
