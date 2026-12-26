/* GT PSP EBOOT 0x00442854 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void * r8u_fn_00442854(R8uV00442854_1 * value, R8uV00442854_2 * other, R8uV00442854_4 * value3)
{
    s16 tmp;
    u32 tmp2;
    void * tmp3;
    R8uV00442854_0 * tmp4;

    tmp4 = GT_LOAD_P(R8uV00442854_0, value3->f_c);
    tmp = GT_LOAD_P(R8uV00442854_5, value3->f_8)->f_6;
    other->f_4 = other->f_4 + -1;
    if (tmp4 == 0) {
        other->f_0 = tmp;
        if (tmp == -1) {
            other->f_2 = -1;
        }
    }  else {
        tmp4->f_6 = tmp;
        if (tmp == -1) {
            other->f_2 = (short)(((u8 *)(tmp4) - (u8 *)(GT_LOAD_P(void, GT_LOAD_P(R8uV00442854_3, other->f_8)->f_0))) >> 3);
        }
    }
    tmp3 = 0;
    if (-1 < tmp) {
        tmp3 = GT_LOAD_P(void, GT_LOAD_P(R8uV00442854_3, other->f_8)->f_0) + tmp * 8;
    }
    tmp2 = value3->f_4;
    GT_STORE_P(value->f_c , tmp4);
    value->f_4 = tmp2;
    GT_STORE_P(value->f_8 , tmp3);
    return value;
}