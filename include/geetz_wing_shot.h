#ifndef MML2_GEETZ_WING_SHOT_H
#define MML2_GEETZ_WING_SHOT_H

#include "collision_shape.h"
#include "scene_objects.h"
#include "effect_sprite.h"
#include "packet_tags.h"

#define GEETZ_WING_SHOT_DATA(self) ((GeetzWingShotData *)&(self)->data)

extern CollisionShape g_geetzWingShotCollisionShape;
void DrawGeetzWingShotSprites(SceneObject *self);

typedef struct GeetzWingShotSprites {
    EffectSprite outer;
    EffectSprite inner;
    SpritePacket glow;
} GeetzWingShotSprites;

#define GEETZ_WING_SHOT_PACKED_GLOW_SIZE 0x800000

#endif
