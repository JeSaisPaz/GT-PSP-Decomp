/* GT PSP EBOOT 0x0044b694 - translated from EBOOT decompilation */
#include "r8u_t10.h"

u32 r8u_fn_0044b694(R8uV0044b694_0 * value, R8uV0044b694_1 * value2)
{
    R8uV0044b694_2 * ptr;
    R8uV0044b694_3 * ptr2;
    s32 tmp;
    s32 tmp2;
    R8uV0044b694_4 * ptr3;
    R8uV0044b694_5 * ptr4;
    s32 tmp3;

    ptr4 = GT_LOAD_P(R8uV0044b694_5, value->f_8);
    ptr3 = GT_LOAD_P(R8uV0044b694_4, value2->f_8);
    tmp2 =( (u8 *)(GT_LOAD_P(void, value->f_c)) - ((u8 *)ptr4)) >> 3;
    if (tmp2 ==( (u8 *)(GT_LOAD_P(void, value2->f_c)) - ((u8 *)ptr3)) >> 3) {
        if (tmp2 < 1) {
            return 1;
        }
        tmp3 = 0;
        tmp = ptr4->f_0;
        while (tmp3 = tmp3 + 1, tmp == ptr3->f_0) {
            ptr = (void *)(((s32 *)ptr4)+ 1);
            ptr2 = (void *)(((s32 *)ptr3)+ 1);
            ptr4 = (void *)(((s32 *)ptr4)+ 2);
            ptr3 = (void *)(((s32 *)ptr3)+ 2);
            if (ptr->f_0 != ptr2->f_0) {
                return 0;
            }
            if (tmp2 == tmp3) {
                return 1;
            }
            tmp = ptr4->f_0;
        }
    }
    return 0;
}