/* GT PSP EBOOT 0x00186f30 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_0018544c(void * p0, u32 p1);
extern void r8u_call_0018552c(u32 p0, void * p1);
extern void r8u_call_001856cc(void * p0, u32 p1);
extern void r8u_call_001860cc(u32 p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_002692d4(void * p0, void * p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004880c4[];
extern u8 r8u_data_0049f9e8[];
extern u8 r8u_data_0049f9f0[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_00186f30(u32 * self, u32 value2, s32 value3, R8uV00186f30_1 * fourth)
{
    R8uV00186f30_0 * tmp = 0;
    R8uV00186f30_1 * ptr = 0;
    u8 tmp2 = 0;
    u8 ptr2[3];
    void * tmp3 = 0;
    void * tmp4 = 0;
    u32 tmp5 = 0;
    s32 ptr3[4];
    s32 tmp6 = 0;

    if (value3 == 0) {
        r8u_call_001856cc(ptr3, value2);
        if (ptr3[0] == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
        }
        r8u_call_0018544c(&tmp4,ptr3[0]);
        r8u_call_002692d4(&tmp5,&tmp4);
        if (self != (void *)&tmp5) {
            r8u_call_00257ad8(self,tmp5);
        }
        r8u_call_002579ec(&tmp5);
        if (((void *)((void *)(r8u_off((void *)(tmp4), -12))) != (void *)r8u_data_00570fd0) && (tmp6 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp4), -4)),0xffffffff), tmp6 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp4), -12))),ptr2);
        }
    }  else {
        if (value3 != 1) {
            return;
        }
        r8u_call_001856cc(ptr3, value2);
        ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        if (ptr == 0) {
            if (ptr3[0] == 0) {
                r8u_call_00257b7c(r8u_data_0049f9f0);
            }
            r8u_call_001860cc(ptr3[0],r8u_data_004880c4);
        }  else {
            if (ptr3[0] == 0) {
                r8u_call_00257b7c(r8u_data_0049f9f0);
                ptr = (void *)GT_LOAD_P(void, fourth->f_0);
            }
            if (ptr == 0) {
                r8u_call_00257b7c(r8u_data_0049f9e8);
                tmp6 = r8u_scalar_00000000;
            }  else {
                tmp = GT_LOAD_P(void, ptr->f_0);
            }
            r8u_vcfn_00186f30_1(GT_LOAD_P(void, tmp->f_c), &tmp3, ptr);
            r8u_call_0018552c(ptr3[0],&tmp3);
            if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp6 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp6 < 1)) {
                r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),&tmp2);
            }
        }
    }
    r8u_call_002579ec(ptr3);
    return;
}