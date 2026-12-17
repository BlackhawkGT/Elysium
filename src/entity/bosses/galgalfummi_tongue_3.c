#include "entity.h"
#include "galgalfummi_tongue.h"
#include "galgalfummi_tongue_segment.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "random.h"
#include "entity_allocators.h"

#define SEGMENT_DATA(segment) ((GalgalfummiTongueSegment *)&((Model *)(segment))->matrix)

/* 0x800FB090 */
void GalgalfummiTongue_UpdateSegmentChain(uint8_t *head)
{
    Model *self = (Model *)head;
    GalgalfummiTongueHead *data = &((GalgalfummiTongueModel *)head)->work.tongueHead;
    Model *segment;
    GalgalfummiTongueSegment *segmentData;
    short heading;
    int i;

    if (self->state >= 1 && self->state <= 3) {
        segment = (Model *)data->segments[0];
        segment->position.coordinates = self->position.coordinates;
        heading = self->rotation.heading;
        i = (short)self->turnAcceleration - heading;
        if (i >= 2048) {
            i -= 4096;
        }
        if (i < -2048) {
            i += 4096;
        }
        if (i > 256) {
            self->turnAcceleration = heading + 256;
        } else if (i < -256) {
            self->turnAcceleration = heading - 256;
        }
        if (*(short *)&self->pitchAcceleration > self->life + 132) {
            *(short *)&self->pitchAcceleration = self->life + 132;
        }
        if (*(short *)&self->pitchAcceleration < -384) {
            *(short *)&self->pitchAcceleration = -384;
        }
        switch ((signed char)self->spawn.settings.spawnSetting) {
            case 0:
                segment->rotation.pitch = self->pitchAcceleration;
                segment->rotation.heading =
                    (g_cosTable64[(signed char)self->spawn.settings.spawnSetting2 + 8] >> 4) + self->rotation.heading;
                segment->rotation.roll = self->rotation.roll;
                break;
            case 1:
                segment->rotation.pitch = self->pitchAcceleration;
                segment->rotation.heading =
                    self->rotation.heading - (g_cosTable64[(signed char)self->spawn.settings.spawnSetting2 + 8] >> 4);
                segment->rotation.roll = self->rotation.roll;
                break;
            case 2:
                segment->rotation.pitch =
                    (g_cosTable64[((signed char)self->spawn.settings.spawnSetting2 * 4) & 0x3c] >> 6) +
                    self->pitchAcceleration;
                segment->rotation.heading = (short)self->turnAcceleration;
                segment->rotation.roll = self->rotation.roll;
                break;
            case 3:
                segment->rotation.pitch = self->pitchAcceleration;
                segment->rotation.heading =
                    (g_cosTable64[((signed char)self->spawn.settings.spawnSetting2 * 16) & 0x30] >> 7) +
                    (short)self->turnAcceleration;
                segment->rotation.roll = self->rotation.roll;
                break;
            case 4:
                segment->rotation.pitch = self->pitchAcceleration;
                segment->rotation.heading =
                    (g_cosTable64[((signed char)self->spawn.settings.spawnSetting2 * 2 + 8) & 0x3f] >> 3) +
                    self->rotation.heading;
                segment->rotation.roll = self->rotation.roll;
                break;
            case 5:
                segment->rotation.pitch = self->pitchAcceleration;
                segment->rotation.heading =
                    self->rotation.heading -
                    (g_cosTable64[((signed char)self->spawn.settings.spawnSetting2 * 2 + 8) & 0x3f] >> 3);
                segment->rotation.roll = self->rotation.roll;
                break;
        }
        self->spawn.settings.spawnSetting2++;
    }
    switch (self->state) {
        case 0:
            data->flags = 0;
            for (i = 0; i < 16; i++) {
                segment = CreateStageModel();
                if (segment != 0) {
                    segmentData = SEGMENT_DATA(segment);
                    data->segments[i] = (uint8_t *)segment;
                    segment->flags = 1;
                    segment->type = 0x2c;
                    segment->variant = i + 1;
                    segment->spawnFlags |= 6;
                    segment->spawn.spawnSettings = 0;
                    ENTITY_START_STATE(segment, 0);
                    segmentData->flags = 0;
                    segmentData->owner = data->owner;
                    if ((signed char)self->spawn.settings.spawnSetting == 1) {
                        segmentData->flags |= 2;
                    }
                }
            }
            switch ((signed char)self->spawn.settings.spawnSetting) {
                case 0:
                    self->spawn.settings.spawnSetting = NEXT_RANDOM2() & 3;
                    break;
                case 1:
                    data->flags |= 2;
                    self->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 1) + 4;
                    break;
                case 2:
                case 3:
                case 4:
                case 5:
                    break;
            }
            self->spawn.settings.spawnSetting2 = 0;
            self->spawn.settings.spawnSetting4 = 0;
            self->spawn.settings.spawnSetting3 = 0;
            self->state++;
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting4 >= 16) {
                data->timer = 16;
                self->state++;
                break;
            }
            segment = (Model *)data->segments[(signed char)self->spawn.settings.spawnSetting4];
            segmentData = SEGMENT_DATA(segment);
            if ((data->flags & 2) == 0) {
                segmentData->length = (signed char)self->spawn.settings.spawnSetting < 2 ? 164 : 144;
            } else {
                segmentData->length = 64;
            }
            segment->state++;
            if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
                segmentData->flags |= 1;
            } else {
                segmentData->parent = (Model *)data->segments[(signed char)self->spawn.settings.spawnSetting4 - 1];
                GalgalfummiTongue_FollowParentMatrix(segment);
            }
            self->spawn.settings.spawnSetting4++;
            for (i = 1; i < (signed char)self->spawn.settings.spawnSetting4 - 2; i++) {
                GalgalfummiTongue_FollowParent((Model *)data->segments[i]);
            }
            for (i = 0; i < (signed char)self->spawn.settings.spawnSetting4; i++) {
                segment = (Model *)data->segments[i];
                segment->spawn.settings.spawnSetting4++;
            }
            break;
        case 2:
            data->timer--;
            if (data->timer == 0) {
                self->state++;
            }
            for (i = 1; i < 16; i++) {
                GalgalfummiTongue_FollowParent((Model *)data->segments[i]);
            }
            break;
        case 3:
            self->spawn.settings.spawnSetting4--;
            RemoveModel(data->segments[(signed char)self->spawn.settings.spawnSetting4]);
            if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
                self->state++;
                break;
            }
            for (i = 1; i < (signed char)self->spawn.settings.spawnSetting4 - 1; i++) {
                GalgalfummiTongue_FollowParent((Model *)data->segments[i]);
            }
            segment = (Model *)data->segments[(signed char)self->spawn.settings.spawnSetting4 - 1];
            segmentData = SEGMENT_DATA(segment);
            segmentData->flags |= 1;
            for (i = 0; i < (signed char)self->spawn.settings.spawnSetting4; i++) {
                segment = (Model *)data->segments[i];
                segment->spawn.settings.spawnSetting4--;
            }
            break;
        case 4:
            self->spawn.settings.spawnSetting3 = 1;
            if ((signed char)data->owner->spawn.settings.spawnSetting2 != 0) {
                data->owner->spawn.settings.spawnSetting3 = 1;
            }
            break;
    }
}

/* 0x800FB050 */
void UpdateGalgalfummiTongue(Model *self)
{
    if (self->variant == 0) {
        GalgalfummiTongue_UpdateSegmentChain((unsigned char *)self);
        return;
    }
    GalgalfummiTongue_UpdateHitSphereAndDraw(self);
}
