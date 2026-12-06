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
  };

  return player;
}

void UpdatePlayer(Player *player, float delta)
{
  // TODO: add Android joystick

  if (!player->squid.directionLocked)
  {
    player->squid.direction.x = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
    player->squid.direction.y = IsKeyDown(KEY_S) - IsKeyDown(KEY_W);
    player->squid.direction = Vector2Normalize(player->squid.direction);
  }

  if (IsKeyPressed(KEY_SPACE))
  {
    player->squid.dashBuffer = DASH_WINDOW;
  }

  UpdateSquid(&player->squid, delta);

  Vector2 positionRounded = (Vector2){
    .x = ROUND_FUNCTION(player->squid.position.x),
    .y = ROUND_FUNCTION(player->squid.position.y)
  };
  player->camera.target = positionRounded;
}
