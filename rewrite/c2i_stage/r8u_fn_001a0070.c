/* GT PSP EBOOT 0x001a0070 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_0019f130(void * p0);
extern u32 r8u_call_0019f868(float p0, float p1, void * p2, u32 p3);
extern void r8u_call_003f1adc(void * p0);
extern u8 r8u_data_004ca7c0[];

void r8u_fn_001a0070(R8uV001a0070_0 * self)
{
    s32 tmp = 0;
    s32 * ptr = 0;
    u32 pair[2];

    ptr = (void *)(((s32 *)self)+ 0x4f);
    r8u_call_003f1adc(ptr);
    GT_STORE_P(self->f_140 , ((u8 *)ptr));
    pair[0] = gt_u32_from_ptr(r8u_data_004ca7c0);
    GT_STORE_P(self->f_13c , ((u8 *)ptr));
    /* the slot gets {table, self} as one two-word record */
    pair[1] = gt_u32_from_ptr(self);
    r8u_vcfn_001a0070_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a0070_1, self->f_0)->f_134), self, pair);
    tmp = r8u_call_0019f130(self);
    if (tmp == 0) {
        r8u_call_0019f868(0.0f,0.0f,self,1);
    }
    return;
}