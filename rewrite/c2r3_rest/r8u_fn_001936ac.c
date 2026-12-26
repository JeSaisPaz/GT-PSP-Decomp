/* GT PSP EBOOT 0x001936ac - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00192570(void * p0, u32 p1);
extern void r8u_call_00193034(u32 p0, void * p1, u32 p2);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a02e0[];
extern u8 r8u_data_004a03bc[];
extern GT_PTR32(void) r8u_scalar_00000000;

void r8u_fn_001936ac(u32 value, u32 value2, s32 value3, R8uV001936ac_1 * value4)
{
    u32 tmp = 0;
    R8uV001936ac_0 * tmp2 = 0;
    R8uV001936ac_2 * ptr = 0;
    s32 tmp3 = 0;
    s32 ptr2[3];

    (void)value;

    if (value3 == 1) {
        r8u_call_00192570(ptr2, value2);
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a03bc);
        }
        r8u_call_00193034(ptr2[0],value4,0);
        r8u_call_002579ec(ptr2);
    }  else if (value3 == 2) {
        r8u_call_00192570(&tmp3, value2);
        if (tmp3 == 0) {
            r8u_call_00257b7c(r8u_data_004a03bc);
            ptr = GT_LOAD_P(R8uV001936ac_2, value4->f_4);
        }  else {
            ptr = GT_LOAD_P(R8uV001936ac_2, value4->f_4);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a02e0);
            tmp2 = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp2 = GT_LOAD_P(R8uV001936ac_0, ptr->f_0);
        }
        tmp = r8u_vcfn_001936ac_1(GT_LOAD_P(void, tmp2->f_30), ptr);
        r8u_call_00193034(tmp3,value4,tmp);
        r8u_call_002579ec(&tmp3);
    }
    return;
}