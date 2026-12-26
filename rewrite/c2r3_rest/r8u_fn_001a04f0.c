/* GT PSP EBOOT 0x001a04f0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_0019f348(u32 p0, void * p1, void * p2, void * p3);
extern void r8u_call_0019f54c(void * p0, u32 p1);
extern void r8u_call_00240d9c(void * p0, u32 p1, u32 p2, u32 p3);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a0bf4[];
extern u8 r8u_data_004a0d28[];
extern u8 r8u_data_004f2ed8[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001a04f0(u32 * self, u32 value2, s32 value3, R8uV001a04f0_2 * fourth)
{
    R8uV001a04f0_0 * tmp = 0;
    R8uV001a04f0_2 * ptr = 0;
    u32 * ptr2 = 0;
    u8 tmp2 = 0;
    u8 ptr3[3];
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    s32 tmp5 = 0;
    void * tmp6 = 0;
    u32 ptr4[3];
    s32 tmp7 = 0;

    if (0 < value3) {
        ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a0bf4);
            tmp7 = r8u_scalar_00000000;
        }  else {
            tmp = GT_LOAD_P(void, ptr->f_0);
        }
        r8u_vcfn_001a04f0_1(GT_LOAD_P(void, tmp->f_c), &tmp6, ptr);
        r8u_call_0019f54c(&tmp5,value2);
        if (tmp5 == 0) {
            r8u_call_00257b7c(r8u_data_004a0d28);
        }
        tmp7 = r8u_call_0019f348(tmp5,&tmp6,ptr3,ptr4);
        r8u_call_002579ec(&tmp5);
        if (tmp7 == 0) {
            ptr2 = &tmp4;
            r8u_call_00257ab8(ptr2,r8u_data_004f2ed8);
            if (self != ptr2) {
                r8u_call_00257ad8(self,tmp4);
            }
        }  else {
            ptr2 = &tmp3;
            r8u_call_00240d9c(ptr2,tmp7,ptr4[0],ptr3[0]);
            if (self != ptr2) {
                r8u_call_00257ad8(self,tmp3);
            }
        }
        r8u_call_002579ec(ptr2);
        if (((void *)((void *)(r8u_off((void *)(tmp6), -12))) != (void *)r8u_data_00570fd0) && (tmp7 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp6), -4)),0xffffffff), tmp7 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp6), -12))),&tmp2);
        }
    }
    return;
}