#include "birdbot.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "object_functions.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800ED564 */
void Birdbot_GlydesBaseA_BlinkTwiceAndAnimateOnSignal(Actor *self)
{
    uint8_t *data = self->data.bytes;
    EventScene *scene = &g_eventScene;
    BirdbotPilot_GlydesBaseA_BlinkPartsDuringCue(self, (struct BirdbotData *)data, 15, 30);
    BirdbotPilot_GlydesBaseA_BlinkPartsDuringCue(self, (struct BirdbotData *)data, 40, 60);
    switch (scene->cueTime) {
        case 15:
        case 40:
            BIRDBOT_DATA(self)->sceneTimer = 1;
            break;
        case 30:
        case 60:
            BirdbotPilot_ShowSecondBlinkPart(self, (struct BirdbotData *)self->data.bytes);
            break;
    }
    switch (self->step) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step = 1;
                self->animation = 70;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
            }
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting != (signed char)self->spawn.settings.spawnSetting2) {
                self->step = 2;
                self->animation = 71;
                self->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting;
            }
            break;
    }
}
