#ifndef MML2_PS1_LIBETC_H
#define MML2_PS1_LIBETC_H

int ResetCallback(void);
int StopCallback(void);
int VSync(int mode);
int VSyncCallback(void (*function)(void));
long SetVideoMode(long mode);

#endif
