#include <raylib.h>
#include <raymath.h>

#include "squid.h"

Squid SpawnSquid(Vector2 spawnPosition)
{
  Squid squid = {
    .position = spawnPosition,
    .velocity = Vector2Zero(),
    .direction = Vector2Zero(),
    .dashRemainingDuration = 0.0f,
    .dashRemainingCooldown = DASH_COOLDOWN,
    .dashBuffer = 0,
  };

  return squid;
}

bool DashWanted(Squid *squid)
{
  return squid->dashBuffer > 0;
}

bool DashActive(Squid *squid)
{
  return squid->dashRemainingDuration > 0.0f;
}

bool DashStart(Squid *squid)
{
  if (squid->dashRemainingCooldown > 0.0f)
  {
    return false;
  }

  squid->dashRemainingDuration = DASH_DURATION;
  squid->directionLocked = true;
  return true;
}

void DashFinish(Squid *squid)
{
  squid->dashRemainingCooldown = DASH_COOLDOWN;
  squid->dashRemainingDuration = 0.0f;
  squid->directionLocked = false;
  squid->dashFailed = false;
}

void UpdateSquid(Squid *squid, float delta)
{
  float speed = SQUID_SPEED;

  if (DashWanted(squid))
  {
    squid->dashFailed = !DashStart(squid);
    squid->dashBuffer -= 1;
    if (squid->dashBuffer < 0)
    {
      squid->dashBuffer = 0;
    }
  }

  if (DashActive(squid)) // switch to 'else-if' if any weird bugs appear
  {
    speed += DASH_FORCE;
    squid->dashRemainingDuration -= delta;
    if (squid->dashRemainingDuration <= 0.0f)
    {
      DashFinish(squid);
      speed = SQUID_SPEED;
    }
  }
  else if (squid->dashRemainingCooldown > 0.0f)
  {
    squid->dashRemainingCooldown -= delta;
  }

  squid->velocity = Vector2Scale(squid->direction, speed * delta);
  squid->position = Vector2Add(squid->position, squid->velocity);
}

void DrawSquid(Squid *squid)
{
  Vector2 positionRounded = (Vector2){
    .x = ROUND_FUNCTION(squid->position.x),
    .y = ROUND_FUNCTION(squid->position.y)
  };
  DrawCircleV(positionRounded, SQUID_RADIUS, DashActive(squid) ? SKYBLUE : BLUE);

  if (Vector2LengthSqr(squid->direction) <= 0.2*0.2)
  {
    return;
  }

  Vector2 directionIndicatorOffset = Vector2Scale(squid->direction, SQUID_RADIUS);
  Vector2 directionIndicatorPosition = Vector2Add(positionRounded, directionIndicatorOffset);

  DrawCircleV(directionIndicatorPosition, 1, WHITE);
}
