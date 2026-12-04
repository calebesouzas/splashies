#include <raylib.h>

#include "screen.h"

int main(void)
{
#if !defined(ANDROID)
  SetConfigFlags(FLAG_FULLSCREEN_MODE);
#endif // !ANDROID

  InitWindow(0, 0, "Splashies");
  RenderTexture virtualScreen = SetupScreenTexture();

  while (!WindowShouldClose())
  {
    BeginDrawing();
      BeginTextureMode(virtualScreen);
        ClearBackground(BLACK);
        DrawFPS(5, 5);
      EndTextureMode();

      DrawUpscaledScreen(virtualScreen);
    EndDrawing();
  }

  UnloadRenderTexture(virtualScreen);
  CloseWindow();
  return 0;
}
