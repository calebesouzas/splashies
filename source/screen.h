#ifndef SCREEN_H
#define SCREEN_H

#define PIXEL_SCREEN_WIDTH 320
#define PIXEL_SCREEN_HEIGHT 180

RenderTexture SetupScreenTexture(void);
void DrawUpscaledScreen(RenderTexture screen);

Vector2 GetVirtualScreenDimensions(void);
Vector2 GetVirtualScreenCenter(void);
Vector2 GetVirtualScreenPositionByPercentage(float xPercentage, float yPercentage);

int GetVirtualScreenWidth(void);
int GetVirtualScreenHeight(void);

Vector2 GetScreenDimensions(void);
float GetScreenWidthPercentage(float percentage);
float GetScreenHeightPercentage(float percentage);
Vector2 GetScreenPositionByPercentage(float xPercentage, float yPercentage);

#endif
