#include "ink.h"

#include <raymath.h>

bool UpdateInkBullet(InkBullet *bullet, float delta)
{
  if (bullet->remainingDistance <= 0.0f)
    return true;

  bool finish = false;

  bullet->velocity = Vector2Scale(bullet->direction, INK_BULLET_SPEED * bullet->forceRatio);
  Vector2 positionDelta = Vector2Scale(bullet->velocity, delta);
  float distance = Vector2Length(positionDelta);

  if (distance > bullet->remainingDistance)
  {
    finish = true;
    positionDelta = Vector2Scale(Vector2Normalize(positionDelta), bullet->remainingDistance);
  }
  else
  {
    bullet->remainingDistance -= distance;
  }

  bullet->position = Vector2Add(bullet->position, positionDelta);
  return finish;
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

  Vector4 outlineColor = {1, 1, 1, bullet->forceRatio};
  DrawCircleLinesV(positionRounded, INK_BULLET_RADIUS, ColorFromNormalized(outlineColor));
}

void DrawInkOrb(InkOrb *orb)
{
  Vector2 positionRounded = {
    .x = floorf(orb->position.x),
    .y = floorf(orb->position.y)
  };
  Vector2 direction = Vector2Normalize(Vector2Subtract(orb->position, *orb->squidPosition));
  Vector2 reachPreview = Vector2Add(orb->position,
      Vector2Scale(direction, INK_BULLET_INITIAL_DISTANCE));
  Vector2 reachPreviewRounded = {
    .x = floorf(reachPreview.x),
    .y = floorf(reachPreview.y)
  };

  Color previewColor = ColorAlpha(WHITE, INK_BULLET_PREVIEW_ALPHA);
  DrawLineEx(positionRounded, reachPreviewRounded, INK_ORB_RADIUS, previewColor);

  Vector3 orbHsv = ColorToHSV(DARKBLUE);
  orbHsv.z -= 0.1; // 10% darker

  Color orbColor = ColorFromHSV(orbHsv.x, orbHsv.y, orbHsv.z);
  DrawCircleV(positionRounded, INK_ORB_RADIUS, orbColor);
}

void DrawInkEntity(InkEntity *entity)
{
  switch (entity->variant)
  {
    case INK_BULLET:
      DrawInkBullet(&entity->as.bullet);
      break;
    case INK_ORB:
      DrawInkOrb(&entity->as.orb);
      break;
    case INK_STORED:
      break;
  }
}

void InkSetOrb(InkEntity *entity, Vector2 newPosition)
{
  entity->variant = INK_ORB;
  InkOrb *orb = &entity->as.orb;

  orb->position = newPosition;
  orb->squidPosition = entity->squidPosition;
}

void InkSetBullet(InkEntity *entity, Vector2 direction, float forceRatio)
{
  Vector2 orbPosition = entity->as.orb.position;

  entity->variant = INK_BULLET;
  InkBullet *bullet = &entity->as.bullet;

  bullet->direction = direction;
  bullet->position = orbPosition;
  bullet->velocity = Vector2Zero();
  bullet->remainingDistance = INK_BULLET_INITIAL_DISTANCE;
  bullet->forceRatio = forceRatio;
}
