/* GT PSP EBOOT 0x0019f744 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_0016b1bc(void *, u32, void *);
extern u32 r8u_call_0019f130(void * p0);
extern void r8u_call_00207e48(void * p0, u32 p1, void * p2);
extern void r8u_call_0020dbf0(void * p0, u32 p1, void * p2);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257b7c(void * p0);
extern u8 r8u_data_004a0d34[];
extern u8 r8u_data_004a0d44[];

void * r8u_fn_0019f744(void * value, u32 value2, R8uV0019f744_2 * value3)
{
    void * found;
    R8uV0019f744_0 * table;
    GT_PTR32(int) ptr[4];
    s32 number;
    u32 differs;

    found = r8u_call_0016b1bc(value, value2, value3);
    if (found != 0 || (value3->f_24 != 1 && value3->f_24 != 2)) {
        return found;
    }
    number = r8u_call_0019f130(value);
    if (number != 0) {
        value = r8u_word_ptr(number);
    }
    if (value3->f_24 == 1) {
        r8u_call_0020dbf0(ptr,value2,value);
    } else {
        r8u_call_00207e48(ptr,value2,value);
    }
    if (GT_LOAD_P(s32, ptr[0]) == 0) {
        r8u_call_00257b7c(value3->f_24 == 1 ? r8u_data_004a0d34 : r8u_data_004a0d44);
    }
    table = r8u_word_ptr(*GT_LOAD_P(s32, ptr[0]));
    differs = r8u_vcfn_0019f744_1(GT_LOAD_P(void, table->f_108), GT_LOAD_P(s32, ptr[0]));
    r8u_call_002579ec(ptr);
    return gt_ptr_from_u32(differs != 0 ? 2 : 0);
}
