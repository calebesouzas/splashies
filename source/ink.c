#include "ink.h"

#include <raymath.h>

bool UpdateInkBullet(InkBullet *bullet, float delta)
{
  if (bullet->remainingTime <= 0.0f)
    return true;

  bullet->velocity = Vector2Scale(bullet->direction, INK_BULLET_SPEED);
  Vector2 positionDelta = Vector2Scale(bullet->velocity, delta);
  bullet->position = Vector2Add(bullet->position, positionDelta);

  bullet->remainingTime -= delta;
  return false;
}

void UpdateInkEntity(InkEntity *entity, float delta)
{
  if (entity->variant == INK_BULLET)
    if (UpdateInkBullet(&entity->as.bullet, delta))
      entity->variant = INK_STORED;
}

void DrawInkBullet(InkBullet *bullet)
{
  Vector2 positionRounded = {
    .x = floorf(bullet->position.x),
    .y = floorf(bullet->position.y)
  };
  DrawCircleV(positionRounded, INK_BULLET_RADIUS, INK_BULLET_COLOR);
}

void DrawInkEntity(InkEntity *entity)
{
  if (entity->variant == INK_BULLET)
    DrawInkBullet(&entity->as.bullet);
}
