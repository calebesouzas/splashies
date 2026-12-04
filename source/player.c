#include <math.h>

#include <raylib.h>
#include <raymath.h>

#include "player.h"

Player SpawnPlayer(Vector2 spawnPosition)
{
  Player player = {
    .squid = SpawnSquid(spawnPosition),
    .inputDirection = (Vector2){0.0f, 0.0f},
  };

  return player;
}

void UpdatePlayer(Player *player, float delta)
{
  // TODO: add Android joystick

  Vector2 direction = {
    IsKeyDown(KEY_D) - IsKeyDown(KEY_A),
    IsKeyDown(KEY_S) - IsKeyDown(KEY_W)
  };

  direction = Vector2Normalize(direction);

  player->squid.velocity = Vector2Scale(direction, SQUID_SPEED * delta);

  player->squid.position = Vector2Add(player->squid.position, player->squid.velocity);
}

#define ROUND_FUNCTION floorf
void DrawPlayer(Player *player)
{
  Vector2 positionRounded = (Vector2){
    .x = ROUND_FUNCTION(player->squid.position.x),
    .y = ROUND_FUNCTION(player->squid.position.y)
  };
  DrawCircleV(positionRounded, SQUID_RADIUS, BLUE);
}
