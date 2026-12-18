// shim: no console on Caracal bare-metal; printf is a no-op
#ifndef SHIM_PRINTF_H
#define SHIM_PRINTF_H
#define printf(...) ((void)0)
#define puts(s) ((void)0)
#endif
