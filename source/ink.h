#ifndef INK_H
#define INK_H

#include <raylib.h>

#define INK_ORB_RADIUS 2.0f

typedef struct {
  Vector2 position;
} InkOrb;

#define INK_BULLET_RADIUS 3.0f
#define INK_BULLET_COLOR DARKBLUE
#define INK_BULLET_SPEED 200.0f
#define INK_BULLET_INITIAL_TIME 1.0f
#define INK_BULLET_INITIAL_DISTANCE 100

typedef struct {
  Vector2 position;
  Vector2 velocity;
  Vector2 direction;
  float remainingTime;
  float remainingDistance;
  float forceRatio;
} InkBullet;

typedef enum {
  INK_STORED,
  INK_ORB,
  INK_BULLET,
} InkVariant;

typedef struct {
  InkVariant variant;
  union {
    InkOrb orb;
    InkBullet bullet;
  } as;
} InkEntity;

void UpdateInkEntity(InkEntity *entity, float delta);
bool UpdateInkBullet(InkBullet *bullet, float delta);

void DrawInkBullet(InkBullet *bullet);
void DrawInkEntity(InkEntity *entity);

#endif /* INK_H */
