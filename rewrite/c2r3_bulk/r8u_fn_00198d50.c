/* GT PSP EBOOT 0x00198d50 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00198764(void * p0, u32 p1, u32 p2, void * p3, void * p4);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00294a70(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern u8 r8u_data_00488454[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_00198d50(u32 * self)
{
    s32 tmp = 0;
    u8 tmp2 = 0;
    u8 ptr[3];
    u8 ptr2[4];
    void * tmp3 = 0;
    u32 tmp4 = 0;

    r8u_call_00381eb8(&tmp3,r8u_data_00488454,ptr);
    r8u_call_00294a70(ptr2);
    r8u_call_00198764(&tmp4,0,0,&tmp3,ptr2);
    if (self != &tmp4) {
        r8u_call_00257ad8(self,tmp4);
    }
    r8u_call_002579ec(&tmp4);
    r8u_call_002579ec(ptr2);
    if (((void *)((void *)(((u8 *)tmp3)+ -0xc)) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(((u8 *)tmp3)+ -4),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(((u8 *)tmp3)+ -0xc)),&tmp2);
    }
    return;
}