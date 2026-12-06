# Vlogmas: Building Pip 🤖🎄

19 episodes, 6–24 December.
- **Part 1 (ep 1–10):** re-create what's already done, from the first idea on 20 November to the new face.
- **Part 2 (ep 11–19):** film the build as it happens.

Pip is a small desk companion robot with an animated face on a round touch screen, one waving arm and a pastel-pink 3D-printed body. Pip is connected to n8n so it can react to real things in your day.

**Every episode has the same shape (30–60 s):**
1. **Wake-up (2 s):** Pip's eyes open. Use the same shot every day.
2. **Hook (3 s):** one line, also written as on-screen text.
3. **The story (20–40 s):** the shots below.
4. **Payoff (5 s):** the new thing, seen or working.
5. **Cliffhanger (3 s):** what happens tomorrow.

---

## Where Part 1's footage comes from

| Footage | How to get it |
|---|---|
| **3D body models** | Install **OpenSCAD** (free, openscad.org) → open `body/robot.scad` → press **F5** → drag to rotate while screen-recording. |
| **The rejected round head** | Same, but open `body/robot_round.scad`. |
| **The rejected pink + purple version** | In `robot.scad`, change line 7 to `accent = [0.75,0.6,1];` → F5 → record → change it back. |
| **Final body picture** | `previews/body_v3_final.png` |
| **Pip's first faces** | `previews/pip_faces_preview.png` |
| **The new face designs** | The Robot Face Preview page. Click styles and moods while screen-recording. Its **Old version (for filming)** button shows the earlier Sleepy and Love faces. |
| **Your chats with Claude** | Screen-record yourself scrolling through them. Your real messages make the story feel genuine. |
| **Parts and orders** | Screenshots of your orders, the real board and the servo in your hand. |
| **The 3D printing** | Ask your friend for a phone clip or time-lapse of the printer. Even 5 seconds is gold. |
| **You** | Hands at your desk, your reactions, plus voiceover. |

---

## Part 1: the story so far (re-create these)

### Ep 1 · 6 Dec · Meet Pip (the idea)
- **Hook:** "I'm building a tiny robot for my desk 🤖"
- **Shots:** your desk, empty spot where Pip will live · scroll through your first chat with Claude · the final body picture as a teaser
- **Say:** "I wanted a little desk companion. A face that blinks, an arm that waves, and connected to my AI workflows so it reacts to my day. Its name is Pip."
- **Payoff:** the pink Pip render, slowly zooming in
- **Cliffhanger:** "First problem: what is Pip's brain?"

### Ep 2 · 7 Dec · Choosing Pip's brain
- **Hook:** "This €36 board will be my robot's brain"
- **Shots:** the round-screen board (photo or real) · close-ups of what it has: touchscreen, speaker, microphone, motion sensor · the tiny SG90 servo · screenshots of your orders
- **Say:** "A round 1.46-inch touchscreen with Wi-Fi, a speaker, a mic and a motion sensor, all on one board. Plus a tiny motor for the arm."
- **Payoff:** board + servo side by side in your palm
- **Cliffhanger:** "Next: giving Pip a body."

### Ep 3 · 8 Dec · Designing the body (version 1)
- **Hook:** "My robot's first body was… round"
- **Shots:** OpenSCAD: `robot_round.scad` rotating · then the pink + purple version
- **Say:** "I designed the body with AI as code you can 3D print. First a round head. Then pink and purple. Neither felt like Pip yet."
- **Payoff:** a quick flip between the two rejected versions
- **CTA:** "Which do you prefer? The next one is coming tomorrow."

### Ep 4 · 9 Dec · The final body
- **Hook:** "This is Pip's final body 💗"
- **Shots:** OpenSCAD: `robot.scad` rotating slowly · zoom in on the heart on its chest, the antennas, the little feet, the waving arm
- **Say:** "Rounded-square head, pear-shaped body, a heart on its chest. Pastel pink with sage green arms and antennas."
- **Payoff:** the full 360° turn
- **Cliffhanger:** "But I don't own a 3D printer…"

### Ep 5 · 10 Dec · Sending it to a friend to print
- **Hook:** "My friend is 3D printing my robot"
- **Shots:** the folder of parts (8 files) · the printing README with colours and print settings · your friend's printer clip if you have it
- **Say:** "Eight parts. Pink for the head and body, sage green for the arms and antennas. My friend prints the face plate first as a test, to check that the screen fits."
- **Payoff:** printer footage or the parts list
- **Cliffhanger:** "Meanwhile: Pip's first face."

### Ep 6 · 11 Dec · Pip's first face
- **Hook:** "My robot's first face (version 1)"
- **Shots:** `pip_faces_preview.png`, zooming from mood to mood: neutral, happy, love, sleepy, surprised, sad, thinking · the speech bubble "Blackbird on the balcony!"
- **Say:** "Seven moods, random blinks, and a speech bubble so Pip can tell me things."
- **Payoff:** the speech bubble
- **Cliffhanger:** "Why would a robot talk about blackbirds? Tomorrow."

### Ep 7 · 12 Dec · Making Pip useful with n8n
- **Hook:** "My desk robot is connected to my AI workflows"
- **Shots:** n8n canvas (or a screen recording of the chat about it) · a list of ideas on screen: meeting heads-up, renewal closed 🎉, bird of the day, hydration nudge, Dutch word of the day
- **Say:** "Pip can receive messages from n8n. A deal closes, Pip waves. Meeting in five minutes, Pip taps. A blackbird sings on my balcony, Pip tells me."
- **Payoff:** "Blackbird on the balcony!" bubble again, now with context
- **CTA:** "What would you want your desk robot to tell you?"

### Ep 8 · 13 Dec · Redesigning the face
- **Hook:** "I wasn't happy with my robot's face, so I redesigned it"
- **Shots:** your message "i saw a tool that allows me to record myself and blink and smile" · the face preview: Glow → Sparkle → Eyes + mouth → Pixel → Round eyes · turn on lashes
- **Say:** "I wanted it cuter. I tried four styles, then asked for round eyes… with lashes."
- **Payoff:** Round eyes + lashes, Happy
- **Cliffhanger:** "But how does Pip sleep?"

### Ep 9 · 14 Dec · Sleepy and love (and a bug)
- **Hook:** "I designed how my robot falls asleep 😴"
- **Shots:** preview with **Old version** ON → Sleepy (squinty) → your message asking for "rounded lines with lashes" → Old version OFF → Sleepy with curves and z's · then Love: old version without lashes → "the love one still doesn't show lashes" → fixed
- **Say:** "Peacefully asleep with little z's. And heart eyes that finally got their lashes."
- **Payoff:** z's floating up, then pulsing hearts
- **Cliffhanger:** "Tomorrow: the final face."

### Ep 10 · 15 Dec · The final face
- **Hook:** "Pip's final face 🤍"
- **Shots:** preview: round white eyes with lashes → **Play all moods** · scroll through the code
- **Say:** "Round white eyes, lashes in every mood. It blinks, looks around and even naps by itself."
- **Payoff:** the moods montage
- **Cliffhanger:** "Now it's time to build the real thing."

---

## Part 2: film these as they happen

| Ep | Date | Episode | Key shot |
|---|---|---|---|
| 11 | 16 Dec | **Plot twist: Pip is yellow!** My friend's video of the print + unboxing the board · ask: keep yellow or make it pink? | your friend's clip: the yellow head turning, the teal antennas |
| 11b | (bonus) | Holding the real Pip body for the first time + measuring the board: does it fit? | the board going into the face plate |
| 12 | 17 Dec | The face plate fit test (the first print) | the board clicking into the ring, or the fail + fix |
| 13 | 18 Dec | **First upload: Pip's face comes alive** 🎉 | your reaction when the eyes open for the first time |
| 14 | 19 Dec | Bugs and fixes | the error → the fix → it works |
| 15 | 20 Dec | **Assembling the body** | a time-lapse of parts coming together, head on the neck |
| 16 | 21 Dec | Wiring the arm: Pip's first wave 👋 | the arm moving for the first time |
| 17 | 22 Dec | Touch reactions: tap = happy + wave, hold = love, shake = surprised | your finger → Pip reacting |
| 18 | 23 Dec | Pip's first n8n skill | a real trigger, e.g. a calendar event → Pip taps |
| 19 | 24 Dec | **Final reveal** + Pip wishes everyone a merry Christmas · teaser: the balcony bird station in January 🐦 | Pip on your desk, waking up, waving |

**If parts arrive late:** move Part 2 episodes later, or add a "waiting for parts" episode, like ideas for Pip's skills or a bird-station teaser. Part 1 buys you 10 days.

---

## Filming tips
- **Screen glare:** tap Pip's screen in your camera app and lower the exposure so the eyes aren't white blobs.
- **Overhead shots:** a cheap phone stand for hands + parts + laptop.
- **Batch Part 1:** all 10 episodes can be recorded in two sessions, because the footage already exists.
- **Same desk, same light** every day makes the series feel like one story.
- **Captions:** on-screen hook text + "Day X of 19" + a question + hashtags:
  #vlogmas #robot #esp32 #3dprinting #n8n #womenintech #diy
