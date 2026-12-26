/* GT PSP EBOOT 0x001a1868 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0019e9e4(void * p0);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00331254(void * p0, u32 p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_003f1adc(void * p0);
extern void r8u_call_003f338c(void * p0, u32 p1);
extern void r8u_call_003f3980(void * p0, u32 p1);
extern u8 r8u_data_004b6d20[];
extern u8 r8u_data_004b6f78[];
extern u8 r8u_data_00570fd0[];

u32 r8u_fn_001a1868(R8uV001a1868_0 * self)
{
    s32 tmp = 0;
    void * tmp2 = 0;
    u32 * ptr = 0;
    u8 tmp3 = 0;
    u8 tmp4 = 0;
    u8 ptr2[14];
    s32 tmp5 = 0;

    GT_STORE_P(self->f_0 , r8u_data_004b6d20);
    GT_STORE_P(self->f_38 , r8u_data_004b6f78);
    r8u_call_003f3980((void *)(((u32 *)self)+ 0x5b),self->f_174);
    r8u_call_003f338c((void *)(((u32 *)self)+ 0x55),self->f_15c);
    r8u_call_002579ec((void *)(((u32 *)self)+ 0x54));
    if (self->f_144 != 0) {
        r8u_call_00257930(self->f_144);
    }
    r8u_call_003f1adc((void *)(((u32 *)self)+ 0x4f));
    ptr = (void *)(GT_LOAD_P(void, self->f_130) + -0xc);
    if (ptr == (void *)r8u_data_00570fd0) {
        tmp2 = GT_LOAD_P(void, self->f_12c);
    }  else {
        tmp5 = r8u_call_0035c804(GT_LOAD_P(void, self->f_130) + -4,0xffffffff);
        if (tmp5 < 1) {
            r8u_call_0038142c(ptr,ptr2);
            tmp2 = GT_LOAD_P(void, self->f_12c);
        }  else {
            tmp2 = GT_LOAD_P(void, self->f_12c);
        }
    }
    if ((void *)((void *)(r8u_off((void *)(tmp2), -12))) == (void *)r8u_data_00570fd0) {
        tmp2 = GT_LOAD_P(void, self->f_128);
    }  else {
        tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp2), -4)),0xffffffff);
        if (tmp < 1) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp2), -12))),&tmp4);
            tmp2 = GT_LOAD_P(void, self->f_128);
        }  else {
            tmp2 = GT_LOAD_P(void, self->f_128);
        }
    }
    if (((void *)((void *)(r8u_off((void *)(tmp2), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp2), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp2), -12))),&tmp3);
    }
    r8u_call_0019e9e4(self);
    r8u_call_00331254(self,400,4);
    return 0;
}