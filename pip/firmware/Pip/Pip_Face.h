#pragma once
// Pip's face: round white eyes with lashes, cheeks, speech bubble and idle animations (LVGL 8.3)
#include <lvgl.h>

enum PipMood {
  MOOD_NEUTRAL = 0,
  MOOD_HAPPY,
  MOOD_LOVE,
  MOOD_SLEEPY,
  MOOD_SURPRISED,
  MOOD_SAD,
  MOOD_THINKING,
  MOOD_ANGRY,
  MOOD_SHY,
  MOOD_COUNT
};

void        Face_Init(void);                              // build the face on the active screen
void        Face_SetMood(PipMood mood);                   // switch expression
PipMood     Face_GetMood(void);
void        Face_Say(const char *text, uint32_t ms = 4000); // show a message under the eyes
void        Face_Blink(void);                             // one blink now
void        Face_LookAt(int dx, int dy);                  // move the eyes (pixels, about -40..40)

const char *Face_MoodName(PipMood mood);                  // MOOD_HAPPY -> "happy"
PipMood     Face_MoodFromName(const char *name);          // "happy" -> MOOD_HAPPY (unknown -> neutral)

// Touch callbacks (set them from your .ino)
typedef void (*FaceTouchCb)(void);
void        Face_OnTap(FaceTouchCb cb);
void        Face_OnLongPress(FaceTouchCb cb);
