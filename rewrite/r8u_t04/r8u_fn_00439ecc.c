/* GT PSP EBOOT 0x00439ecc - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern void r8u_call_002cefe8(u32 p0);
extern void r8u_call_00439aa0(u32 p0);

void r8u_fn_00439ecc(s32 value)
{
    s32 tmp;
    s32 tmp2;

    tmp2 = 0x80;
    tmp = value + 0xc;
    do {
        tmp2 = tmp2 + -1;
        r8u_call_002cefe8(tmp);
        tmp = tmp + 0x7c;
    }  while (tmp2 != 0);
    r8u_call_00439aa0(value);
    return;
}