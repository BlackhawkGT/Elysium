#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "units.h"
#include "work_point.h"

/* 0x800ED0CC */
void AddUnitHitSphere(Unit *unit)
{
    FlutterSceneEffectData *data = (FlutterSceneEffectData *)&unit->data;
    data->hit.x = unit->position.x;
    data->hit.z = unit->position.z;
    data->hit.flags = 0;
    g_workPoint.point.x = unit->position.x;
    g_workPoint.point.y = unit->position.y;
    g_workPoint.point.z = unit->position.z;
    AddHitSphere(&g_workPoint.point.x, &data->hit,
                 ((unsigned)unit->index << 24) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | (data->size >> 3),
                 unit->spawn.settings.spawnSetting2 | (HIT_NO_DANGER_WARNING | HIT_ATTACK | HIT_KNOCKDOWN));
}

extern uint16_t g_arcAndBounceStartValues[];

/* 0x800ED154 */
void AddUnitHitSphereBySubtype(Unit *unit)
{
    FlutterSceneEffectData *data = (FlutterSceneEffectData *)&unit->data;
    data->hit.x = unit->position.x;
    data->hit.z = unit->position.z;
    data->hit.flags = 0;
    g_workPoint.point.x = unit->position.x;
    g_workPoint.point.y = unit->position.y;
    g_workPoint.point.z = unit->position.z;
    AddHitSphere(&g_workPoint.point.x, &data->hit,
                 ((unsigned)unit->index << 24) | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) |
                     (g_arcAndBounceStartValues[unit->variant] >> 3),
                 HIT_NO_DANGER_WARNING | HIT_ATTACK | 4);
}
