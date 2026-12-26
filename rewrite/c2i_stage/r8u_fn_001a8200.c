/* GT PSP EBOOT 0x001a8200 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a33b8(u32 p0, void * p1);
extern void r8u_call_001a80a0(float p0, float p1, float p2, float p3, void * p4);
extern void r8u_call_003304e0(void * p0);
extern u32 r8u_call_0033057c(void * p0);
extern u32 r8u_scalar_004da760;
extern u32 r8u_scalar_004da764;
extern u8 r8u_data_004f0acc[];

u32 r8u_fn_001a8200(R8uV001a8200_0 * self)
{
    float color[4];

    r8u_call_003304e0(r8u_data_004f0acc);
    if ((char)self->f_6c != '\0') {
        color[0] = 0.0f;
        color[1] = 0.0f;
        color[2] = 0.0f;
        color[3] = 1.0f;
        r8u_vcfn_001a8200_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a8200_1, self->f_0)->f_108), self, color);
        r8u_call_001a80a0(0.0f,0.0f,gt_fpu_from_bits(r8u_scalar_004da764),gt_fpu_from_bits(r8u_scalar_004da760),self);
    }
    if (self->f_68 != 0) {
        r8u_call_001a33b8(self->f_68,self);
    }
    return r8u_call_0033057c(r8u_data_004f0acc);
}