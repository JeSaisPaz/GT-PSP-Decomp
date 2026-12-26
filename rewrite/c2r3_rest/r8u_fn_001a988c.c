/* GT PSP EBOOT 0x001a988c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a48fc(u32 p0, u32 p1, u32 p2, u32 p3, u32 p4, u32 p5);
extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u8 r8u_data_004a10bc[];
extern u8 r8u_data_004a10c4[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_001a988c(void * self, u32 value2, s32 value3, R8uV001a988c_1 * fourth)
{
    R8uV001a988c_0 * tmp = 0;
    R8uV001a988c_2 * ptr = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    s32 ptr2[3];

    if (value3 == 4) {
        r8u_call_001a7370(ptr2, value2);
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(R8uV001a988c_0, ptr->f_0);
        }
        tmp2 = gt_fpu_bits(r8u_vcfn_001a988c_1(GT_LOAD_P(void, tmp->f_54), ptr));
        ptr = (void *)GT_LOAD_P(void, fourth->f_4);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
        }
        tmp3 = gt_fpu_bits(r8u_vcfn_001a988c_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a988c_0, ptr->f_0)->f_54), ptr));
        ptr = (void *)GT_LOAD_P(void, fourth->f_8);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
        }
        tmp4 = gt_fpu_bits(r8u_vcfn_001a988c_3(GT_LOAD_P(void, GT_LOAD_P(R8uV001a988c_0, ptr->f_0)->f_54), ptr));
        ptr = (void *)GT_LOAD_P(void, fourth->f_c);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
        }
        tmp5 = gt_fpu_bits(r8u_vcfn_001a988c_4(GT_LOAD_P(void, GT_LOAD_P(R8uV001a988c_0, ptr->f_0)->f_54), ptr));
        tmp2 = r8u_call_001a48fc(tmp2,tmp3,tmp4,tmp5,ptr2[0],0);
        r8u_call_00281b1c(&tmp6,tmp2);
        if ((void *)self != (void *)&tmp6) {
            r8u_call_00257ad8(self,tmp6);
        }
        r8u_call_002579ec(&tmp6);
        r8u_call_002579ec(ptr2);
    }
    return;
}