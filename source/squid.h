#ifndef SQUID_H
#define SQUID_H

#include <raylib.h>
#include <math.h>

#define SQUID_RADIUS 6 // px
#define SQUID_SPEED 20 // px/s

#define DASH_FORCE 30 // px/s (usage: speed bonus with direction lock)
#define DASH_DURATION 0.2 // s
#define DASH_COOLDOWN 1.0 // s
#define DASH_WINDOW 12

#include "ink.h"

typedef struct {
  Vector2 position;
  Vector2 velocity;
  Vector2 direction;
  float dashRemainingDuration;
  float dashRemainingCooldown;
  unsigned short dashBuffer;
  bool dashFailed;
  bool directionLocked;
  InkEntity ink;
} Squid;

Squid SpawnSquid(Vector2 spawnPosition);
void UpdateSquid(Squid *squid, float delta);
void DrawSquid(Squid *squid);

bool DashWanted(Squid *squid);
bool DashActive(Squid *squid);
bool DashStart(Squid *squid);
void DashFinish(Squid *squid);

#endif /* SQUID_H */
