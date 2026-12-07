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

Joystick SetupJoystick(Vector2 screenPosition, float radius, float extra, float knobRadius);
Vector2 GetJoystickDirection(Joystick *joystick);
void DrawJoystick(Joystick *Joystick);
void UpdateTouchHUD(Joystick *joystick);

#endif /* ANDROID_H */
