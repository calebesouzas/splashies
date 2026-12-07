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
#ifdef ANDROID
  float baseRadius = GetScreenWidthPercentage(10.0f);
  float extraRadius = GetScreenWidthPercentage(20.0f);
  float knobRadius = GetScreenWidthPercentage(5.0f);
  Vector2 joystickPosition = GetScreenPositionByPercentage(20.0f, 70.0f);
  player.touchJoystick = SetupJoystick(joystickPosition, baseRadius, extraRadius, knobRadius);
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

        DrawFPS(1, 1);
      EndTextureMode();

      DrawUpscaledScreen(virtualScreen);
#ifdef ANDROID
      for (int i = 0; i < GetTouchPointCount(); i++)
      {
        DrawCircleV(GetTouchPosition(i), 7.0f, YELLOW);
      }
      DrawJoystick(&player.touchJoystick);
#endif
    EndDrawing();
  }

  UnloadRenderTexture(virtualScreen);
  CloseWindow();
  return 0;
}
