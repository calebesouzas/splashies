#ifndef SQUID_H
#define SQUID_H

#include <raylib.h>
#include <math.h>

#define SQUID_RADIUS 6 // px
#define SQUID_SPEED 50 // px/s

#define DASH_FORCE 200 // px/s (usage: replace speed)
#define DASH_DURATION 0.2 // s

// real distance: 200px * 0.2s = 40px

#define DASH_COOLDOWN 1.0 // s
#define DASH_WINDOW 12

#include "ink.h"

#define INK_RELEASE_COOLDOWN 0.2
#define INK_RELEASE_WINDOW 6

#define SHOOT_FIELD_RADIUS (SQUID_RADIUS * 4)

typedef struct {
  Vector2 position;
  Vector2 velocity;
  Vector2 direction;
  float dashRemainingDuration;
  float dashRemainingCooldown;
  unsigned short dashBuffer;
  unsigned short inkReleaseBuffer;
  bool dashFailed;
  bool inkReleaseFailed;
  bool directionLocked;
  InkEntity ink;
  float inkRemainingCooldown;
} Squid;

Squid SpawnSquid(Vector2 spawnPosition);
void SetupSquid(Squid *squid);
void UpdateSquid(Squid *squid, float delta);
void DrawSquid(Squid *squid);

bool DashWanted(Squid *squid);
bool DashActive(Squid *squid);
bool DashStart(Squid *squid);
void DashFinish(Squid *squid);

#endif /* SQUID_H */
