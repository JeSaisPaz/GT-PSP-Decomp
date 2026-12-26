/* GT PSP EBOOT 0x001a9a98 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a65a0(u32 p0);
extern void r8u_call_001a7370(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a10c4[];

void r8u_fn_001a9a98(u32 * self, u8 * other)
{
    s32 tmp = 0;
    s32 tmp2 = 0;
    u32 tmp3 = 0;
    s32 ptr[2];

    r8u_call_001a7370(ptr, other);
    if (ptr[0] == 0) {
        r8u_call_00257b7c(r8u_data_004a10c4);
    }
    tmp = r8u_call_001a65a0(ptr[0]);
    r8u_call_002579ec(ptr);
    if (tmp != 0) {
        tmp2 = tmp;
        r8u_call_00257ab8(&tmp3,&tmp2);
        if (self != (void *)&tmp3) {
            r8u_call_00257ad8(self,tmp3);
        }
        r8u_call_002579ec(&tmp3);
    }
    return;
}