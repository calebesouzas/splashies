#include <raylib.h>
#include <raymath.h>

#include "screen.h"
#include "squid.h"
#include "player.h"

int main(void)
{
#if !defined(ANDROID)
  SetConfigFlags(FLAG_FULLSCREEN_MODE);
#endif // !ANDROID

  InitWindow(0, 0, "Splashies");
  RenderTexture virtualScreen = SetupScreenTexture();

  Player player = SpawnPlayer(Vector2Zero());

  while (!WindowShouldClose())
  {
    UpdatePlayer(&player, GetFrameTime());

    BeginDrawing();
      ClearBackground(BLACK);

      BeginTextureMode(virtualScreen);
        BeginMode2D(player.camera);
          ClearBackground(BLACK);

          DrawSquid(&player.squid);
        EndMode2D();

        DrawFPS(1, 1);
      EndTextureMode();

      DrawUpscaledScreen(virtualScreen);
    EndDrawing();
  }

  UnloadRenderTexture(virtualScreen);
  CloseWindow();
  return 0;
}
