#ifndef PLAYER_H
#define PLAYER_H

#include "squid.h"

typedef struct {
  Camera2D camera;
  Squid squid;
  Vector2 inputDirection;
} Player;

Player SpawnPlayer(Vector2 spawnPosition);
void UpdatePlayer(Player *player, float delta);
void DrawPlayer(Player *player);

#endif /* PLAYER_H */
