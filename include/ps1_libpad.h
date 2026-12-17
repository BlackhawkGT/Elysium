#ifndef MML2_PS1_LIBPAD_H
#define MML2_PS1_LIBPAD_H

void PadInitDirect(unsigned char *port0, unsigned char *port1);
void PadStartCom(void);
int PadGetState(int port);
int PadInfoMode(int port, int term, int offset);
int PadSetActAlign(int port, unsigned char *alignment);
int PadSetMainMode(int port, int offset, int lock);
void PadSetAct(int port, unsigned char *actuators, int count);

#endif
