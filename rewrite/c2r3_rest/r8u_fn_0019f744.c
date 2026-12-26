/* GT PSP EBOOT 0x0019f744 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_0016b1bc(void);
extern u32 r8u_call_0019f130(void * p0);
extern void r8u_call_00207e48(void * p0, u32 p1, void * p2);
extern void r8u_call_0020dbf0(void * p0, u32 p1, void * p2);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a0d34[];
extern u8 r8u_data_004a0d44[];

void * r8u_fn_0019f744(void * value, u32 value2, R8uV0019f744_2 * value3)
{
    R8uV0019f744_0 * tmp = 0;
    R8uV0019f744_0 * tmp2 = 0;
    GT_PTR32(int) ptr[4];
    s32 tmp3 = 0;
    s32 tmp4 = 0;

    tmp = r8u_call_0016b1bc();
    if (tmp == 0) {
        if (value3->f_24 == 1) {
            tmp3 = r8u_call_0019f130(value);
            if (tmp3 != 0) {
                value = r8u_word_ptr(tmp3);
            }
            r8u_call_0020dbf0(ptr,value2,value);
            if (GT_LOAD_P(s32, ptr[0]) == 0) {
                r8u_call_00257b7c(r8u_data_004a0d34);
                tmp3 = r8u_scalar_00000000;
            }  else {
                tmp3 = *GT_LOAD_P(s32, ptr[0]);
            }
            tmp2 = 0;
            tmp3 = r8u_vcfn_0019f744_1(GT_LOAD_P(void, tmp->f_108), GT_LOAD_P(s32, ptr[0]));
            if (tmp3 != 0) {
                tmp4 = 2;
            }
            r8u_call_002579ec(ptr);
            return tmp2;
        }
        if (value3->f_24 != 2) {
            return 0;
        }
        tmp4 = r8u_call_0019f130(value);
        if (tmp4 != 0) {
            value = r8u_word_ptr(tmp4);
        }
        r8u_call_00207e48(ptr,value2,value);
        if (GT_LOAD_P(s32, ptr[0]) == 0) {
            r8u_call_00257b7c(r8u_data_004a0d44);
            tmp4 = r8u_scalar_00000000;
        }  else {
            tmp4 = *GT_LOAD_P(s32, ptr[0]);
        }
        tmp4 = r8u_vcfn_0019f744_2(GT_LOAD_P(void, tmp2->f_108), GT_LOAD_P(s32, ptr[0]));
        if (tmp4 != 0) {
            tmp3 = 2;
        }
        r8u_call_002579ec(ptr);
    }
    return tmp;
}