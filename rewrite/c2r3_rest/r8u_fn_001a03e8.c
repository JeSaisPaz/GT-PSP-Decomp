/* GT PSP EBOOT 0x001a03e8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_0019f2c4(u32 p0, void * p1);
extern void r8u_call_0019f54c(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00293a6c(void * p0, u32 p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a0bf4[];
extern u8 r8u_data_004a0d28[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001a03e8(u32 * self, u32 value2, s32 value3, R8uV001a03e8_1 * fourth)
{
    u32 tmp = 0;
    R8uV001a03e8_0 * tmp2 = 0;
    R8uV001a03e8_1 * ptr = 0;
    u8 ptr2[4];
    void * tmp3 = 0;
    s32 tmp4 = 0;
    u32 tmp5 = 0;
    s32 tmp6 = 0;

    if (0 < value3) {
        r8u_call_0019f54c(&tmp4, value2);
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_004a0d28);
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a0bf4);
            tmp6 = r8u_scalar_00000000;
        }  else {
            tmp2 = GT_LOAD_P(void, ptr->f_0);
        }
        r8u_vcfn_001a03e8_1(GT_LOAD_P(void, tmp2->f_c), &tmp3, ptr);
        tmp = r8u_call_0019f2c4(tmp4,&tmp3);
        r8u_call_00293a6c(&tmp5,tmp);
        if (self != (void *)&tmp5) {
            r8u_call_00257ad8(self,tmp5);
        }
        r8u_call_002579ec(&tmp5);
        if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp6 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp6 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),ptr2);
        }
        r8u_call_002579ec(&tmp4);
    }
    return;
}