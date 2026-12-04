#include "squid.h"

Squid SpawnSquid(Vector2 spawnPosition)
{
  Squid squid = {
    .position = spawnPosition,
    .velocity = (Vector2){0.0f, 0.0f},
  };

  return squid;
}
