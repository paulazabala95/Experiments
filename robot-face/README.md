# Robot Face 🤖

A cute animated face for the **Waveshare ESP32-S3-Touch-LCD-1.46** (412×412 round screen).

- `preview.html` is the browser preview where the face was designed.
- `RobotFace/RobotFace.ino` is the Arduino code for the board.

**The face:** round white eyes with eyelashes, Happy as the home face. It also has Neutral, Sad, Surprised, Sleepy (closed curved eyes and floating z's), Angry, Love (pink heart eyes with lashes) and Shy.

**What it does by itself:** blinks (sometimes twice), looks around, breathes gently, has little mood moments every 6 to 14 seconds, naps for 25 seconds after being awake 90 seconds, then wakes up surprised.

---

## Put it on your board: step by step

### 1. Install the Arduino IDE
Download it free from **arduino.cc/en/software** and install it like any app.

### 2. Add ESP32 support
1. Open Arduino IDE and go to **File → Preferences** (on Mac: **Arduino IDE → Settings**).
2. In **Additional boards manager URLs**, paste:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. Click **OK**.
4. Go to **Tools → Board → Boards Manager**, search **esp32**, and install **esp32 by Espressif Systems**. This takes a few minutes.

### 3. Install the screen library
Go to **Tools → Manage Libraries**, search **GFX Library for Arduino** (by Moon On Our Nation), and click **Install**.

### 4. Open the robot code
Open `RobotFace/RobotFace.ino` in the Arduino IDE. The file must stay inside a folder named `RobotFace`.

### 5. Connect the board
Plug the board into your computer with a **USB-C data cable**. Some cables only charge, so if nothing shows up in step 6, try another cable.

### 6. Choose these settings in the Tools menu
| Setting | Choose |
|---|---|
| Board | **ESP32S3 Dev Module** |
| Port | the new port that appeared when you plugged in the board |
| PSRAM | **OPI PSRAM** |
| USB CDC On Boot | **Enabled** |

### 7. Upload
Click the **→ Upload** arrow at the top left and wait for **Done uploading**. Your robot's face should appear! 🎉

---

## Play with it
Open **Tools → Serial Monitor**, set the speed to **115200**, and type a mood:
`happy`, `neutral`, `sad`, `surprised`, `sleepy`, `angry`, `love` or `shy`.
Type `auto` to let it live on its own again.

## If something goes wrong
- **Upload fails / no port shows up:** hold the **BOOT** button on the board, press and release **RESET**, then let go of **BOOT** and try Upload again. Also try another USB-C cable.
- **Screen stays black but upload worked:** check **PSRAM** is set to **OPI PSRAM**. If it still doesn't work, try **QSPI PSRAM**. The Serial Monitor shows a message if the screen didn't start.
- **Anything else:** copy the red error text from the bottom of the Arduino IDE and send it to Claude.

## Change it yourself
In `RobotFace.ino`:
- **Eye colour:** change `C_EYE = rgb(255, 255, 255)`. Try `rgb(95, 243, 255)` for cyan.
- **How long before it naps:** change `90000` (milliseconds) in the `brain` function.
- **Nap length:** change `25000` in the same function.

## Next ideas
- React to touch (tap → surprised, stroke → love eyes)
- Your own recorded blinks and smiles from the webcam
