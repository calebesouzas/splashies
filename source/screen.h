#ifndef SCREEN_H
#define SCREEN_H

#define PIXEL_SCREEN_WIDTH 320
#define PIXEL_SCREEN_HEIGHT 180

RenderTexture SetupScreenTexture(void);
void DrawUpscaledScreen(RenderTexture screen);

#endif
