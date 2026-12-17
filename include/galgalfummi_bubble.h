#ifndef MML2_GALGALFUMMI_BUBBLE_H
#define MML2_GALGALFUMMI_BUBBLE_H

#include "collision_shape.h"
#include "scene_objects.h"

#define GALGALFUMMI_BUBBLE_DATA(e) ((GalgalfummiBubbleData *)&(e)->data)

extern CollisionShape g_galgalfummiBubbleCollisionShape;
void QueueFadingSpriteAtObject(SceneObject *self);

#endif
