#ifndef ANDROID_H
#define ANDROID_H

#include <raylib.h>

typedef struct {
  struct {
    Vector2 position;
    float radius;
    float extraRadius;
  } base;
  struct {
    Vector2 position;
    float radius;
  } knob;
  bool holding;
} Joystick;

typedef struct {
  Vector2 position;
  float radius;
  bool wasDown;
  bool down;
  bool pressed;
} TouchButton;

typedef struct {
  Joystick joystick;
  TouchButton dashButton;
  TouchButton inkButton;
} TouchHUD;

Joystick SetupJoystick(Vector2 screenPosition, float radius, float extra, float knobRadius);
TouchButton SetupTouchButton(Vector2 screenPosition, float radius);
Vector2 GetJoystickDirection(Joystick *joystick);
void DrawJoystick(Joystick *Joystick);
TouchHUD SetupTouchHUD(void);
void DrawTouchHUD(TouchHUD *hud);
void UpdateTouchHUD(TouchHUD *hud);

#endif /* ANDROID_H */
