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

TouchHUD SetupTouchHUD(void)
{
  TouchHUD hud = {0};

  float baseRadius = GetScreenWidthPercentage(10.0f);
  float extraRadius = GetScreenWidthPercentage(20.0f);
  float knobRadius = GetScreenWidthPercentage(5.0f);
  Vector2 joystickPosition = GetScreenPositionByPercentage(20.0f, 70.0f);
  hud.joystick = SetupJoystick(joystickPosition, baseRadius, extraRadius, knobRadius);

  float buttonRadius = GetScreenWidthPercentage(5);

  Vector2 dashButtonPosition = {
    .x = GetScreenWidthPercentage(85),
    .y = GetScreenHeightPercentage(75)
  };
  hud.dashButton = SetupTouchButton(dashButtonPosition, buttonRadius);

  Vector2 inkButtonPosition = {
    .x = GetScreenWidthPercentage(72),
    .y = GetScreenHeightPercentage(75)
  };
  hud.inkButton = SetupTouchButton(inkButtonPosition, buttonRadius);

  return hud;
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

  TouchButton *inkButton = &hud->inkButton;
  DrawCircleV(inkButton->position, inkButton->radius, inkButton->down? LIGHTGRAY : GRAY);
}

void UpdateTouchHUD(TouchHUD *hud)
{
  int count = GetTouchPointCount();
  Joystick *joystick = &hud->joystick;
  TouchButton *dashButton = &hud->dashButton;
  TouchButton *inkButton = &hud->inkButton;

  joystick->holding = false;

  dashButton->pressed = false;
  dashButton->wasDown = dashButton->down;
  dashButton->down = false;

  inkButton->pressed = false;
  inkButton->wasDown = inkButton->down;
  inkButton->down = false;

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

    dashButton->down = CheckCollisionPointCircle(point, dashButton->position, dashButton->radius);
    dashButton->pressed = dashButton->down && !dashButton->wasDown;

    inkButton->down = CheckCollisionPointCircle(point, inkButton->position, inkButton->radius);
    inkButton->pressed = inkButton->down && !inkButton->wasDown;
  }

  if (!joystick->holding)
  {
    joystick->knob.position = joystick->base.position;
  }
}
