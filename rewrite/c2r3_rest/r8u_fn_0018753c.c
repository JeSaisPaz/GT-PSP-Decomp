/* GT PSP EBOOT 0x0018753c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001856cc(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_002692d4(void * p0, u32 p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void * r8u_call_003815e0(void * p0, void * p1);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_0049f9e8[];
extern u8 r8u_data_0049f9f0[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_0018753c(u32 * self, u32 value2, s32 value3, R8uV0018753c_2 * fourth)
{
    R8uV0018753c_0 * tmp = 0;
    R8uV0018753c_2 * ptr = 0;
    u8 ptr2[4];
    void * tmp2 = 0;
    R8uV0018753c_1 * tmp3 = 0;
    s32 tmp4 = 0;
    u32 ptr3[4];
    s32 tmp5 = 0;

    if (value3 == 0) {
        r8u_call_001856cc(&tmp4, value2);
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
        }
        r8u_call_002692d4(ptr3,tmp4 + 0x120);
        if (self != (void *)ptr3) {
            r8u_call_00257ad8(self,ptr3[0]);
        }
        r8u_call_002579ec(ptr3);
        r8u_call_002579ec(&tmp4);
    }  else if (value3 == 1) {
        r8u_call_001856cc(&tmp3, value2);
        if (tmp3 == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_0049f9e8);
            tmp5 = r8u_scalar_00000000;
        }  else {
            tmp = GT_LOAD_P(void, ptr->f_0);
        }
        r8u_vcfn_0018753c_1(GT_LOAD_P(void, tmp->f_c), &tmp2, ptr);
        r8u_call_003815e0((void *)(((u8 *)tmp3)+ 0x120),&tmp2);
        tmp3->f_1b4 = 1;
        if (((void *)((void *)(r8u_off((void *)(tmp2), -12))) != (void *)r8u_data_00570fd0) && (tmp5 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp2), -4)),0xffffffff), tmp5 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp2), -12))),ptr2);
        }
        r8u_call_002579ec(&tmp3);
    }
    return;
}