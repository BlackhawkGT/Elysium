#include "entity_spawn.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "yosyonke_gallery.h"

extern EntitySpawn g_yosyonkeGalleryArea1Actors[3];
extern EntitySpawn g_yosyonkeGalleryArea1Units[6];
extern EntitySpawn g_yosyonkeGalleryArea1Story16To20Entities[7];

/* 0x800E7834 */
void UpdateYosyonkeGalleryArea1_Story16To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeGalleryArea1Actors, 3);
        SpawnStageEntities(g_yosyonkeGalleryArea1Story16To20Entities, 7);
        state->step++;
    }
    UpdateYosyonkeGalleryStory(state);
}
