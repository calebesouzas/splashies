#include <stdio.h>
#include <math.h>
#include <raylib.h>
#include <raymath.h>

#define PIXEL_SCREEN_WIDTH 320
#define PIXEL_SCREEN_HEIGHT 180

typedef struct {
} World;

int main(void)
{
#if !defined(ANDROID)
  SetConfigFlags(FLAG_FULLSCREEN_MODE);
#endif // !ANDROID

  InitWindow(0, 0, "Splashies");
  RenderTexture screen_texture = LoadRenderTexture(PIXEL_SCREEN_WIDTH, PIXEL_SCREEN_HEIGHT);
  SetTextureFilter(screen_texture.texture, TEXTURE_FILTER_POINT);

  const Rectangle source_rect = {
    .x = 0,
    .y = 0,
    .width = PIXEL_SCREEN_WIDTH,
    .height = -PIXEL_SCREEN_HEIGHT, // negative due to OpenGL reasons
  };
  float scale_factor = fmin(
      GetScreenWidth() / PIXEL_SCREEN_WIDTH,
      GetScreenHeight() / PIXEL_SCREEN_HEIGHT
  );
  const Rectangle target_rect = {
    .x = (GetScreenWidth() - PIXEL_SCREEN_WIDTH * scale_factor) / 2.0f,
    .y = (GetScreenHeight() - PIXEL_SCREEN_HEIGHT * scale_factor) / 2.0f,
    .width = PIXEL_SCREEN_WIDTH * scale_factor,
    .height = PIXEL_SCREEN_HEIGHT * scale_factor,
  };

  while (!WindowShouldClose())
  {
    BeginDrawing();
      ClearBackground(BLACK);
      BeginTextureMode(screen_texture);
        ClearBackground(BLACK);
        DrawFPS(5, 5);
      EndTextureMode();
      DrawTexturePro(screen_texture.texture, source_rect, target_rect, (Vector2){0,0}, 0, WHITE);
    EndDrawing();
  }

  UnloadRenderTexture(screen_texture);
  CloseWindow();
  return 0;
}
