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
    .ink = {
      .variant = INK_STORED,
    },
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
  if (squid->dashRemainingCooldown > 0.0f || Vector2LengthSqr(squid->direction) < EPSILON)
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

void ShootInk(Squid *squid)
{
  squid->ink.variant = INK_BULLET;
  InkBullet *bullet = &squid->ink.as.bullet;
  const InkBullet bulletZero = {0};
  *bullet = bulletZero;

  bullet->direction = Vector2Negate(squid->direction);
  bullet->position = squid->position;
  bullet->remainingTime = INK_BULLET_INITIAL_TIME;
}

void UpdateSquid(Squid *squid, float delta)
{
  float speed = SQUID_SPEED;

  if (DashWanted(squid) && !DashActive(squid))
  {
    if (DashStart(squid))
    {
      ShootInk(squid);
    }
    else
    {
      squid->dashFailed = true;
    }

    squid->dashBuffer -= 1;
    if (squid->dashBuffer < 0)
    {
      squid->dashBuffer = 0;
    }
  }

  if (squid->ink.variant != INK_STORED)
  {
    UpdateInkEntity(&squid->ink, delta);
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
  DrawInkEntity(&squid->ink);

  Vector2 positionRounded = (Vector2){
    .x = floorf(squid->position.x),
    .y = floorf(squid->position.y)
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
