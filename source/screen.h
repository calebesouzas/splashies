#ifndef SCREEN_H
#define SCREEN_H

#define PIXEL_SCREEN_WIDTH 320
#define PIXEL_SCREEN_HEIGHT 180

RenderTexture SetupScreenTexture(void);
void DrawUpscaledScreen(RenderTexture screen);
Vector2 GetVirtualScreenDimensions(void);
Vector2 GetVirtualScreenCenter(void);
float GetVirtualScreenWidth(void);
float GetVirtualScreenHeight(void);

#endif
