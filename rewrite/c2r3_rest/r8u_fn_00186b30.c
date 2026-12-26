/* GT PSP EBOOT 0x00186b30 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001853dc(u32 p0);
extern void r8u_call_0018549c(u32 p0, void * p1);
extern void r8u_call_001856cc(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_002692d4(void * p0, u32 p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004880c4[];
extern u8 r8u_data_0049f9e8[];
extern u8 r8u_data_0049f9f0[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_00186b30(u32 * self, u32 value2, s32 value3, R8uV00186b30_1 * fourth)
{
    u32 tmp = 0;
    R8uV00186b30_0 * tmp2 = 0;
    R8uV00186b30_1 * ptr = 0;
    u8 tmp3 = 0;
    u8 tmp4 = 0;
    u8 ptr2[2];
    void * tmp5 = 0;
    void * tmp6 = 0;
    u32 tmp7 = 0;
    s32 ptr3[4];
    s32 tmp8 = 0;

    if (value3 == 0) {
        r8u_call_001856cc(ptr3, value2);
        if (ptr3[0] == 0) {
            r8u_call_00257b7c(r8u_data_0049f9f0);
        }
        tmp = r8u_call_001853dc(ptr3[0]);
        r8u_call_002692d4(&tmp7,tmp);
        if (self != (void *)&tmp7) {
            r8u_call_00257ad8(self,tmp7);
        }
        r8u_call_002579ec(&tmp7);
        r8u_call_002579ec(ptr3);
    }  else if (value3 == 1) {
        r8u_call_001856cc(ptr3, value2);
        ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        if (ptr == 0) {
            if (ptr3[0] == 0) {
                r8u_call_00257b7c(r8u_data_0049f9f0);
            }
            r8u_call_00381eb8(&tmp5,r8u_data_004880c4,ptr2);
            r8u_call_0018549c(ptr3[0],&tmp5);
            if (((void *)((void *)(r8u_off((void *)(tmp5), -12))) != (void *)r8u_data_00570fd0) && (tmp8 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp5), -4)),0xffffffff), tmp8 < 1)) {
                r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp5), -12))),&tmp3);
            }
        }  else {
            if (ptr3[0] == 0) {
                r8u_call_00257b7c(r8u_data_0049f9f0);
                ptr = (void *)GT_LOAD_P(void, fourth->f_0);
            }
            if (ptr == 0) {
                r8u_call_00257b7c(r8u_data_0049f9e8);
                tmp8 = r8u_scalar_00000000;
            }  else {
                tmp2 = GT_LOAD_P(void, ptr->f_0);
            }
            r8u_vcfn_00186b30_1(GT_LOAD_P(void, tmp2->f_c), &tmp6, ptr);
            r8u_call_0018549c(ptr3[0],&tmp6);
            if (((void *)((void *)(r8u_off((void *)(tmp6), -12))) != (void *)r8u_data_00570fd0) && (tmp8 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp6), -4)),0xffffffff), tmp8 < 1)) {
                r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp6), -12))),&tmp4);
            }
        }
        r8u_call_002579ec(ptr3);
    }
    return;
}