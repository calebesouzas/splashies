#include <raylib.h>
#include <raymath.h>

#ifndef NULL
#define NULL ((void*)0)
#endif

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

bool InkWanted(Squid *squid)
{
  return squid->inkReleaseBuffer > 0;
}

void InkCooldownUpdate(Squid *squid, float delta)
{
  if (squid->inkRemainingCooldown > 0.0f)
    squid->inkRemainingCooldown -= delta;
}

bool InkRelease(Squid *squid)
{
  if (squid->inkRemainingCooldown > 0.0f)
  {
    return false;
  }

  squid->ink.variant = INK_ORB;
  InkOrb *orb = &squid->ink.as.orb;

  Vector2 direction = squid->direction;
  if (Vector2LengthSqr(direction) < 0.2*0.2)
    direction = (Vector2){0.0f, -1.0f};

  orb->position = Vector2Add(squid->position, Vector2Scale(direction, SQUID_RADIUS + 5));

  squid->inkRemainingCooldown = INK_RELEASE_COOLDOWN;
  return true;
}

void ShootFinish(Squid *squid)
{
  squid->inkRemainingCooldown = INK_RELEASE_COOLDOWN;
  squid->inkReleaseFailed = false;
}

void ShootInk(Squid *squid)
{
  if (squid->ink.variant != INK_ORB)
    return;

  InkOrb *orb = &squid->ink.as.orb;

  if (CheckCollisionCircles(squid->position, SHOOT_FIELD_RADIUS, orb->position, INK_ORB_RADIUS))
  {
    Vector2 orbPosition = orb->position; // copy
    float totalDistance = Vector2Distance(squid->position, orbPosition);
    float borderDistance = totalDistance - SQUID_RADIUS;

    orb = NULL;
    squid->ink.variant = INK_BULLET;
    InkBullet *bullet = &squid->ink.as.bullet;

    bullet->direction = Vector2Normalize(Vector2Subtract(orbPosition, squid->position));
    bullet->position = orbPosition;
    bullet->velocity = Vector2Zero();
    bullet->remainingDistance = INK_BULLET_INITIAL_DISTANCE;

#define MIN SQUID_RADIUS
#define MAX SHOOT_FIELD_RADIUS

    bullet->forceRatio = 1 - fmax(0, fmin(1, (borderDistance - MIN) / (MAX - MIN)));

    ShootFinish(squid);
  }
}

void UpdateSquid(Squid *squid, float delta)
{
  float speed = SQUID_SPEED;

  if (DashWanted(squid) && !DashActive(squid))
  {
    if (DashStart(squid))
    {
      ShootInk(squid);
      squid->dashFailed = false;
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

  if (InkWanted(squid))
  {
    squid->inkReleaseBuffer -= 1;
    if (squid->inkReleaseBuffer < 0)
      squid->inkReleaseBuffer = 0;

    if (squid->ink.variant == INK_STORED)
      squid->inkReleaseFailed = !InkRelease(squid);
  }

  InkCooldownUpdate(squid, delta);

  if (squid->ink.variant != INK_STORED)
  {
    UpdateInkEntity(&squid->ink, delta);
  }

  if (DashActive(squid)) // switch to 'else-if' if any weird bugs appear
  {
    speed = DASH_FORCE;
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
