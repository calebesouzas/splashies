#ifndef PLAYER_H
#define PLAYER_H

#include "squid.h"

typedef struct {
  Camera2D camera;
  Squid squid;
} Player;

Player SpawnPlayer(Vector2 spawnPosition);
void UpdatePlayer(Player *player, float delta);

#endif /* PLAYER_H */
