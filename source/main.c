#include <raylib.h>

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
  const Vector2 CENTER = {virtualScreen.texture.width / 2.0f, virtualScreen.texture.height / 2.0f};

  Player player = SpawnPlayer(CENTER);

  while (!WindowShouldClose())
  {
    UpdatePlayer(&player, GetFrameTime());

    BeginDrawing();
      ClearBackground(BLACK);
      BeginTextureMode(virtualScreen);
        ClearBackground(BLACK);

        DrawPlayer(&player);

        DrawFPS(0, 0);
      EndTextureMode();

      DrawUpscaledScreen(virtualScreen);
    EndDrawing();
  }

  UnloadRenderTexture(virtualScreen);
  CloseWindow();
  return 0;
}
