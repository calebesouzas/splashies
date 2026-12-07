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

TouchButton SetupTouchButton(Vector2 screenPosition, float radius)
{
  TouchButton button = {
    .position = screenPosition,
    .radius = radius,
    .down = false,
    .pressed = false
  };
  return button;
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

void DrawTouchHUD(TouchHUD *hud)
{
  DrawJoystick(&hud->joystick);

  TouchButton *dashButton = &hud->dashButton;
  DrawCircleV(dashButton->position, dashButton->radius, dashButton->down? LIGHTGRAY : GRAY);

  float dashPointsDistance = 5.0f;

  Vector2 dashIconBaseOffset0 = {-dashPointsDistance, dashPointsDistance};
  Vector2 dashIconBaseOffset1 = {dashPointsDistance, dashPointsDistance};
  Vector2 dashIconTopOffset = {0, dashPointsDistance};
  DrawTriangle(
      Vector2Add(dashButton->position, dashIconBaseOffset0),
      Vector2Add(dashButton->position, dashIconBaseOffset1),
      Vector2Add(dashButton->position, dashIconTopOffset),
      BLACK
  );
}

void UpdateTouchHUD(TouchHUD *hud)
{
  int count = GetTouchPointCount();
  Joystick *joystick = &hud->joystick;
  TouchButton *dashButton = &hud->dashButton;

  joystick->holding = false;

  dashButton->pressed = false;
  dashButton->wasDown = dashButton->down;
  dashButton->down = false;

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
      continue;
    }

    if (CheckCollisionPointCircle(point, dashButton->position, dashButton->radius))
    {
      dashButton->pressed = !dashButton->down;
      dashButton->down = true;
      continue;
    }
    else
    {
      dashButton->pressed = false;
      dashButton->down = false;
    }
  }

  if (!joystick->holding)
  {
    joystick->knob.position = joystick->base.position;
  }
}
