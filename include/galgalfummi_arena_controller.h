#ifndef MML2_GALGALFUMMI_ARENA_CONTROLLER_H
#define MML2_GALGALFUMMI_ARENA_CONTROLLER_H

struct SmallEntity;

void GalgalfummiArenaController_RemoveWhenIdle(struct SmallEntity *self);
void GalgalfummiArena_SpawnBalfura(struct SmallEntity *spawner);
void GalgalfummiArena_SpawnOtomarn(struct SmallEntity *self, unsigned index);

#endif
