#include "android.h"
#include "screen.h"

#include <raymath.h>

Joystick SetupJoystick(Vector2 screenPosition, float radius, float extra, float knobRadius)
{
  Joystick joystick = {
    .base = {
      .position = screenPosition,
      .radius = radius,
      .extraRadius = extra,
    },
    .knob = {
      .position = screenPosition,
      .radius = knobRadius,
    },
    .holding = false,
  };
  return joystick;
}

Vector2 GetJoystickDirection(Joystick *joystick)
{
  return Vector2Normalize(Vector2Subtract(joystick->knob.position, joystick->base.position));
}

void DrawJoystick(Joystick *joystick)
{
  DrawCircleLinesV(joystick->base.position, joystick->base.radius, GRAY);
  DrawCircleV(joystick->knob.position, joystick->knob.radius, joystick->holding ? LIGHTGRAY : GRAY);
}

void UpdateTouchHUD(Joystick *joystick)
{
  int count = GetTouchPointCount();
  joystick->holding = false;
  float totalRadius = joystick->base.radius + joystick->base.extraRadius;

  for (int i = 0; i < count; i++)
  {
    Vector2 point = GetTouchPosition(i);
    if (CheckCollisionPointCircle(point, joystick->base.position, totalRadius))
    {
      joystick->holding = true;
      joystick->knob.position = point;
      if (Vector2DistanceSqr(joystick->base.position, joystick->knob.position)
          > joystick->base.radius * joystick->base.radius)
      {
        joystick->knob.position = Vector2Add(joystick->base.position,
            Vector2Scale(GetJoystickDirection(joystick), joystick->base.radius));
      }
      break;
    }
  }

  if (!joystick->holding)
  {
    joystick->knob.position = joystick->base.position;
  }
}
