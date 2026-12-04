#ifndef SQUID_H
#define SQUID_H

#include <raylib.h>

#define SQUID_RADIUS 10.0f // px
#define SQUID_SPEED 20 // px/s

typedef struct {
  Vector2 position;
  Vector2 velocity;
} Squid;

Squid SpawnSquid(Vector2 spawnPosition);

#endif /* SQUID_H */
