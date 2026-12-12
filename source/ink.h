#ifndef INK_H
#define INK_H

#include <raylib.h>

#define INK_ORB_RADIUS 2.0f

typedef struct {
  Vector2 position;
  const Vector2 *squidPosition;
} InkOrb;

#define INK_BULLET_RADIUS 3.0f
#define INK_BULLET_COLOR DARKBLUE
#define INK_BULLET_SPEED 200.0f
#define INK_BULLET_INITIAL_DISTANCE 100
#define INK_BULLET_PREVIEW_ALPHA 0.35

typedef struct {
  Vector2 position;
  Vector2 velocity;
  Vector2 direction;
  float remainingDistance;
  float forceRatio;
  const Vector2 *squidPosition;
} InkBullet;

typedef enum {
  INK_STORED,
  INK_ORB,
  INK_BULLET,
} InkVariant;

typedef struct {
  InkVariant variant;
  const Vector2 *squidPosition;
  union {
    InkOrb orb;
    InkBullet bullet;
  } as;
} InkEntity;

void UpdateInkEntity(InkEntity *entity, float delta);
void DrawInkEntity(InkEntity *entity);

void InkSetOrb(InkEntity *entity, Vector2 newPosition);
void InkSetBullet(InkEntity *entity, Vector2 direction, float forceRatio);

#endif /* INK_H */
