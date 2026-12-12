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
  SetupSquid(&player.squid);

#ifdef ANDROID
  player.touchHUD = SetupTouchHUD();
#endif

  while (!WindowShouldClose())
  {
    UpdatePlayer(&player, GetFrameTime());

    BeginDrawing();
      ClearBackground(BLACK);

      BeginTextureMode(virtualScreen);
        BeginMode2D(player.camera);
          ClearBackground(BLACK);

          DrawRectangleV((Vector2){-20, -30}, (Vector2){40, 20}, GRAY);
          DrawSquid(&player.squid);
        EndMode2D();

      EndTextureMode();

      DrawUpscaledScreen(virtualScreen);
#ifdef ANDROID
      for (int i = 0; i < GetTouchPointCount(); i++)
      {
        DrawCircleV(GetTouchPosition(i), 7.0f, YELLOW);
      }
      DrawTouchHUD(&player.touchHUD);
#endif
      Vector2 fpsPosition = {
        .x = GetScreenWidthPercentage(1),
        .y = GetScreenHeightPercentage(1)
      };
      DrawFPS((int) fpsPosition.x, (int) fpsPosition.y);
    EndDrawing();
  }

  UnloadRenderTexture(virtualScreen);
  CloseWindow();
  return 0;
}
