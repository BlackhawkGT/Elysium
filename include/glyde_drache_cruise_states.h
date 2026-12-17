#ifndef MML2_GLYDE_DRACHE_CRUISE_STATES_H
#define MML2_GLYDE_DRACHE_CRUISE_STATES_H
struct Model;
void GlydeDrache_DefensePlatform_StartCruise(struct Model *self);
void GlydeDrache_DefensePlatform_Variant1_StartFlight(struct Model *self);
void GlydeDrache_NinoRoof_StartCruise(struct Model *self);
void GlydeDracheAce_StartCruise(struct Model *self);
void GlydeDracheAce_Variant3_StartWandering(struct Model *self);
void GlydeDrache_DefensePlatform_Cruise(struct Model *self);
void GlydeDrache_FlyToFixedPoint(struct Model *self);
void GlydeDrache_NinoRoof_Cruise(struct Model *self);
void GlydeDracheAce_Cruise(struct Model *self);
void GlydeDrache_SwingInPlace(struct Model *self);
#endif
