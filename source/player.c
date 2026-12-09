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
#ifdef ANDROID
  UpdateTouchHUD(&player->touchHUD);
#endif

  if (!player->squid.directionLocked)
  {
#ifdef ANDROID
    player->squid.direction = GetJoystickDirection(&player->touchHUD.joystick);
#else
    player->squid.direction.x = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
    player->squid.direction.y = IsKeyDown(KEY_S) - IsKeyDown(KEY_W);
    player->squid.direction = Vector2Normalize(player->squid.direction);
#endif
  }

#ifdef ANDROID
  if (player->touchHUD.dashButton.pressed)
#else
  if (IsKeyPressed(KEY_SPACE))
#endif
  {
    player->squid.dashBuffer = DASH_WINDOW;
  }

#ifdef ANDROID
  if (player->touchHUD.inkButton.pressed)
#else
  if (IsKeyPressed(KEY_J))
#endif
  {
    player->squid.inkReleaseBuffer = INK_RELEASE_WINDOW;
  }

  UpdateSquid(&player->squid, delta);

  Vector2 positionRounded = (Vector2){
    .x = floorf(player->squid.position.x),
    .y = floorf(player->squid.position.y)
  };
  player->camera.target = positionRounded;
}
