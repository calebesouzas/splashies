#include <math.h>

#include <raylib.h>
#include <raymath.h>

#include "player.h"
#include "screen.h"

Player SpawnPlayer(Vector2 spawnPosition)
{
  Player player = {
    .camera = {
      .offset = GetVirtualScreenCenter(),
      .target = spawnPosition,
      .rotation = 0.0f,
      .zoom = 1.0f,
    },
    .squid = SpawnSquid(spawnPosition),
    .inputDirection = Vector2Zero(),
  };

  return player;
}

#define ROUND_FUNCTION floorf
void UpdatePlayer(Player *player, float delta)
{
  // TODO: add Android joystick

  player->inputDirection.x = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
  player->inputDirection.y = IsKeyDown(KEY_S) - IsKeyDown(KEY_W);
  player->inputDirection = Vector2Normalize(player->inputDirection);

  player->squid.velocity = Vector2Scale(player->inputDirection, SQUID_SPEED * delta);

  player->squid.position = Vector2Add(player->squid.position, player->squid.velocity);

  Vector2 positionRounded = (Vector2){
    .x = ROUND_FUNCTION(player->squid.position.x),
    .y = ROUND_FUNCTION(player->squid.position.y)
  };
  player->camera.target = positionRounded;
}

void DrawPlayer(Player *player)
{
  Vector2 positionRounded = (Vector2){
    .x = ROUND_FUNCTION(player->squid.position.x),
    .y = ROUND_FUNCTION(player->squid.position.y)
  };
  DrawCircleV(positionRounded, SQUID_RADIUS, BLUE);

  if (Vector2LengthSqr(player->inputDirection) <= 0.2*0.2)
  {
    return;
  }

  Vector2 directionIndicatorOffset = Vector2Scale(player->inputDirection, SQUID_RADIUS);
  Vector2 directionIndicatorPosition = Vector2Add(positionRounded, directionIndicatorOffset);

  DrawCircleV(directionIndicatorPosition, 1, WHITE);
}
