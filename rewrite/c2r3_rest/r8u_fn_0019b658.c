/* GT PSP EBOOT 0x0019b658 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001b65d4(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern u8 r8u_data_004f2ed8[];

void r8u_fn_0019b658(void * value)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;

    r8u_call_001b65d4(value);
    r8u_call_00257ab8(&tmp4,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x160)) != (void *)&tmp4) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x160)),tmp4);
    }
    r8u_call_002579ec(&tmp4);
    r8u_call_00257ab8(&tmp3,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x164)) != (void *)&tmp3) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x164)),tmp3);
    }
    r8u_call_002579ec(&tmp3);
    r8u_call_00257ab8(&tmp2,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x168)) != (void *)&tmp2) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x168)),tmp2);
    }
    r8u_call_002579ec(&tmp2);
    r8u_call_00257ab8(&tmp,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x16c)) != (void *)&tmp) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x16c)),tmp);
    }
    r8u_call_002579ec(&tmp);
    return;
}