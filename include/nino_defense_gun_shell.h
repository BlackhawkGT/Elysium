#ifndef MML2_NINO_DEFENSE_GUN_SHELL_H
#define MML2_NINO_DEFENSE_GUN_SHELL_H

#include "hit_record.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"

typedef uint32_t (*NinoDefenseGunShellStateFunc)(SceneObject *, HitRecord *);
extern NinoDefenseGunShellStateFunc g_ninoDefenseGunShellStates[2];

uint32_t NinoDefenseGunShell_FlyMissile(SceneObject *self, HitRecord *hit);
void NinoDefenseGunShell_RemoveOnHit(SceneObject *self, int mode);
void NinoDefenseGunShell_RemoveAfterFlight(SceneObject *self, int mode);

#endif
