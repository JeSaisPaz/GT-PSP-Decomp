/* GT PSP EBOOT 0x001982cc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00265654(void * p0, u32 p1);
extern void r8u_call_00265d68(void * p0);
extern u32 r8u_call_00277fd0(u32 p0, void * p1, void * p2);

void r8u_fn_001982cc(R8uV001982cc_x * self, u32 value2)
{
    s32 tmp = 0;
    u8 ptr[16];

    tmp = r8u_vcfn_001982cc_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001982cc_0, self->f_0)->f_114), self);
    if (tmp != 0) {
        r8u_call_00265654(ptr,value2);
        r8u_call_00277fd0(tmp,(void *)(((s32 *)self)+ 9),ptr);
        r8u_call_00265d68(ptr);
    }
    return;
}