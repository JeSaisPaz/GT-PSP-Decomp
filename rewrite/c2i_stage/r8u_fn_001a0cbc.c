/* GT PSP EBOOT 0x001a0cbc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0017b1d8(u32 p0, void * p1);
extern void r8u_call_0017b34c(u32 p0, u32 p1);
extern u32 r8u_call_0019f130(void * p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u8 r8u_data_00570fd0[];
extern u8 r8u_data_00570fdc[];

void r8u_fn_001a0cbc(R8uV001a0cbc_1 * value)
{
    u32 tmp2 = 0;
    u32 * ptr = 0;
    u8 ptr2[4];
    GT_PTR32(unsigned char) ptr3[3];
    s32 tmp3 = 0;

    if (value->f_148 != 0) {
        tmp3 = r8u_call_0019f130(value);
        if (tmp3 == 0) {
            tmp2 = value->f_148;
        }  else {
            tmp2 = value->f_148;
            if (((((R8uV001a0cbc_0 *) gt_ptr_from_u32(tmp3))->f_e0) & 0x800000) != 0) {
                r8u_call_0017b34c(tmp2,tmp3 + 0xcc);
                return;
            }
        }
        GT_STORE_P(ptr3[0], r8u_data_00570fdc);
        r8u_call_0017b1d8(tmp2,ptr3);
        ptr = (void *)(GT_LOAD_P(u8, ptr3[0]) + -0xc);
        if ((ptr != (void *)r8u_data_00570fd0) && (tmp3 = r8u_call_0035c804(GT_LOAD_P(u8, ptr3[0]) + -4,0xffffffff), tmp3 < 1)) {
            r8u_call_0038142c(ptr,ptr2);
        }
    }
    return;
}