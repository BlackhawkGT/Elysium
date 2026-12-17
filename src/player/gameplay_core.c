#include "gameplay_update.h"

/* 0x800B01E0 */
void UpdateGameplayFrame(void)
{
    SwitchToFastMemoryStack();
    SOUND_OWNER(SOUND_OWNER_SCENE, RunEventScene()); /* sound range */
    UpdateSpawners();
    ApplyMapPieceHits();
    UpdateSmallEntities();
    SOUND_OWNER(SOUND_OWNER_MEGAMAN, UpdatePlayerInputState()); /* sound range */
    UpdateActors();
    UpdateObjects();
    UpdateUnits();
    UpdateModels();
    ResolveCollisionContacts();
    SOUND_OWNER(SOUND_OWNER_MEGAMAN, UpdatePlayerMotionAndCollision()); /* sound range */
    UpdateEffects();
    SnapshotAndUpdateCameraState();
    UpdateLateUnits();
    UpdateLateModels();
    UpdateLateSmallEntities();
    UpdateHud();
    FinishAutoNav();
    SetUnlockFlagsFromProgress();
    ProcessHitSpheres();
    ClearInitialSceneCommandState();
    RestoreStack();
}
