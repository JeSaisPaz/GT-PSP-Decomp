/* GT PSP EBOOT 0x001a99fc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a10c4[];

void r8u_fn_001a99fc(u32 * self, u32 value2, s32 value3)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    GT_PTR32(void) ptr[2];

    if (value3 == 0) {
        r8u_call_001a7370(ptr, value2);
        if (GT_LOAD_P(void, ptr[0]) == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
        }
        tmp = *(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr[0]) + 0xb8);
        r8u_call_00257ab8(&tmp2,&tmp);
        if (self != (void *)&tmp2) {
            r8u_call_00257ad8(self,tmp2);
        }
        r8u_call_002579ec(&tmp2);
        r8u_call_002579ec(ptr);
    }
    return;
}