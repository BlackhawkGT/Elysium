#ifndef MML2_SMALL_ACTORS_H
#define MML2_SMALL_ACTORS_H

#include "event_scene.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct CalincaRuinsBarrierData {
    uint8_t _00[4];
    uint16_t homeX;
    uint16_t homeZ;
    uint8_t _08[8];
    int16_t timer;
    uint8_t _12[0xe];
} CalincaRuinsBarrierData;
typedef struct NinoGunCrewmanData {
    HitRecord hit;
    int16_t hitHeading;
    uint8_t _0A[0xc];
    uint8_t status;
    uint8_t _17;
    uint8_t frameCount;
    uint8_t contact;
    uint8_t animationFrame;
    uint8_t downCount;
    uint8_t _1C[2];
    uint8_t offScreenTimer;
    uint8_t damageTaken;
} NinoGunCrewmanData;
#define NINO_GUN_CREWMAN_DATA(e) ((NinoGunCrewmanData *)&(e)->data)
/* NinoGunCrewmanData.status bit, set while knocked down or jumping out of the burning gun. */
#define NINO_GUN_CREWMAN_IGNORES_HITS 0x10

typedef struct FloatingTreasureData {
    uint16_t baseY;
    uint16_t bobPhase;
    uint8_t dialogueStarted;
    uint8_t _05[0x1b];
} FloatingTreasureData;

typedef struct DropshipParachuteData {
    struct EntityBody *parent;
    uint8_t _04[8];
    uint16_t height;
    uint8_t _0E[0x12];
} DropshipParachuteData;

typedef struct NinoDefenseGunData {
    HitRecord hit;
    uint8_t _08[8];
    uint8_t foundEntity;
    uint8_t _11;
    uint8_t flags;
    uint8_t leadShift;
    uint8_t smokeIndex;
    uint8_t fireTimer;
    signed char timer;
    uint8_t hitCooldown;
    uint8_t areaSignal;
    union {
        struct {
            uint8_t trackTimer;
            uint8_t _1A[2];
        } tracking;
        uint8_t smokeModelIds[3];
    } trackTimerData;
    uint8_t healCounter;
    uint8_t soundTimer;
    uint8_t _1E[2];
} NinoDefenseGunData;

typedef struct SeraFallingBombData {
    int16_t fadeLeft;
    int16_t _02;
    int16_t frameCount;
    uint8_t _06[2];
    HitRecord hit;
    struct EntityBody *owner;
    uint8_t _14[0xc];
} SeraFallingBombData;

#define SERA_FALLING_BOMB_DATA(e) ((SeraFallingBombData *)&(e)->data)

typedef struct BonBonneData {
    uint32_t hit;
    uint8_t started;
    uint8_t _05[0x1b];
} BonBonneData;

typedef struct ShuData {
    union {
        FaceMotion face;
        struct {
            HitRecord hit;
            int16_t hitHeading;
        } collision;
    } faceData;
    int16_t timer;
    int16_t savedHeading;
    uint8_t status;
    uint8_t contact;
    int16_t targetX;
    int16_t targetZ;
    uint16_t damageTaken;
    uint8_t spotIndex;
    uint8_t animationFrame;
    int16_t soundTimer;
} ShuData;

#define BON_BONNE_DATA(e) ((BonBonneData *)&(e)->data)

#define SHU_DATA(e) ((ShuData *)&(e)->data)
#define SHU_NO_HIT_SPHERE 0x01
#define SHU_IGNORES_HITS 0x02
#define SHU_THROWN 0x04
#define SHU_BOUNCES 0x08
#define SHU_STAYS_ON_LEDGES 0x10
#define SHU_CONTACT_LANDED 0x04
#define SHU_CONTACT_LEDGE 0x08

typedef struct SpinningArmTrapData {
    HitRecord hit;
    uint8_t _08[2];
    int16_t headTurn;
    int16_t topSpeed;
    int16_t timer;
    signed char waitTimer;
    uint8_t _11[0xf];
} SpinningArmTrapData;

#define NINO_DEFENSE_GUN_DATA(e) ((NinoDefenseGunData *)&(e)->data)

typedef struct NinoCrateWorkerData {
    HitRecord hit;
    uint8_t _08[9];
    uint8_t carriedHandle;
    int16_t swing;
    uint8_t _14[0xc];
} NinoCrateWorkerData;

#define NINO_CRATE_WORKER_DATA(e) ((NinoCrateWorkerData *)&(e)->data)

#endif
