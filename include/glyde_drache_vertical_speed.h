#ifndef MML2_GLYDE_DRACHE_VERTICAL_SPEED_H
#define MML2_GLYDE_DRACHE_VERTICAL_SPEED_H
struct Model;
void GlydeDrache_HoverAroundHeight(struct Model *self, int heightAdjust);
int GlydeDrache_SwingVerticalSpeed(struct Model *self, int speed, int limit);
#endif
