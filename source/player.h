#ifndef PLAYER_H
#define PLAYER_H

#include "squid.h"

#ifdef ANDROID
#include "android.h"
#endif

typedef struct {
  Camera2D camera;
  Squid squid;
#ifdef ANDROID
  Joystick touchJoystick;
#endif
} Player;

Player SpawnPlayer(Vector2 spawnPosition);
void UpdatePlayer(Player *player, float delta);

#endif /* PLAYER_H */
