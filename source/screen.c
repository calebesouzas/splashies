#include <math.h>
#include <raylib.h>
#include <raymath.h>

#include "screen.h"

static Rectangle g_source_rect = {0};
static Rectangle g_target_rect = {0};
static float g_scale_factor = 0;
static Vector2 g_dimensions = {0};

Vector2 GetVirtualScreenDimensions(void)
{
  return g_dimensions;
}

Vector2 GetVirtualScreenCenter(void)
{
  return Vector2Scale(GetVirtualScreenDimensions(), 0.5);
}

int GetVirtualScreenWidth(void)
{
  return (int) g_dimensions.x;
}

int GetVirtualScreenHeight(void)
{
  return (int) g_dimensions.y;
}

Vector2 GetVirtualScreenPositionByPercentage(float xPercentage, float yPercentage)
{
  return (Vector2){
    .x = floorf(GetVirtualScreenWidth()/100.0f * xPercentage),
    .y = floorf(GetVirtualScreenHeight()/100.0f * yPercentage)
  };
}

Vector2 GetScreenDimensions(void)
{
  return (Vector2){GetScreenWidth(), GetScreenHeight()};
}

Vector2 GetScreenPositionByPercentage(float xPercentage, float yPercentage)
{
  return (Vector2){
    .x = floorf(GetScreenWidth()/100.0f * xPercentage),
    .y = floorf(GetScreenHeight()/100.0f * yPercentage)
  };
}

float GetScreenWidthPercentage(float percentage)
{
  return GetScreenWidth()/100.0f * percentage;
}

float GetScreenHeightPercentage(float percentage)
{
  return GetScreenHeight()/100.0f * percentage;
}

RenderTexture SetupScreenTexture(void)
{
  RenderTexture screen = LoadRenderTexture(PIXEL_SCREEN_WIDTH, PIXEL_SCREEN_HEIGHT);
  SetTextureFilter(screen.texture, TEXTURE_FILTER_POINT);

  g_dimensions.x = screen.texture.width;
  g_dimensions.y = screen.texture.height;

  g_source_rect.x = 0;
  g_source_rect.y = 0;
  g_source_rect.width = screen.texture.width;
  g_source_rect.height = -screen.texture.height; // negative due to OpenGL reasons

  g_scale_factor = fmin(
      (float) (GetScreenWidth() / screen.texture.width),
      (float) (GetScreenHeight() / screen.texture.height)
  );

  g_target_rect.x = (GetScreenWidth() - screen.texture.width * g_scale_factor) / 2.0f;
  g_target_rect.y = (GetScreenHeight() - screen.texture.height * g_scale_factor) / 2.0f;
  g_target_rect.width = screen.texture.width * g_scale_factor;
  g_target_rect.height = screen.texture.height * g_scale_factor;

  return screen;
}

void DrawUpscaledScreen(RenderTexture screen)
{
  DrawTexturePro(screen.texture, g_source_rect, g_target_rect, (Vector2){0,0}, 0, WHITE);
}
