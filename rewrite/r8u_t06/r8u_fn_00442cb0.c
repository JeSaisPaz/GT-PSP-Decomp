/* GT PSP EBOOT 0x00442cb0 - translated from EBOOT decompilation */
#include "r8u_t06.h"

void * r8u_fn_00442cb0(R8uV00442cb0_1 * value, R8uV00442cb0_2 * other, R8uV00442cb0_4 * value3)
{
    s16 tmp;
    u32 tmp2;
    void * tmp3;
    R8uV00442cb0_0 * tmp4;

    tmp4 = GT_LOAD_P(R8uV00442cb0_0, value3->f_c);
    tmp = GT_LOAD_P(R8uV00442cb0_5, value3->f_8)->f_52;
    other->f_4 = other->f_4 + -1;
    if (tmp4 == 0) {
        other->f_0 = tmp;
        if (tmp == -1) {
            other->f_2 = -1;
        }
    }  else {
        tmp4->f_52 = tmp;
        if (tmp == -1) {
            other->f_2 = (short)(((u8 *)(tmp4) - (u8 *)(GT_LOAD_P(void, GT_LOAD_P(R8uV00442cb0_3, other->f_8)->f_0))) >> 2) * -0x30c3;
        }
    }
    tmp3 = 0;
    if (-1 < tmp) {
        tmp3 = GT_LOAD_P(void, GT_LOAD_P(R8uV00442cb0_3, other->f_8)->f_0) + tmp * 0x54;
    }
    tmp2 = value3->f_4;
    GT_STORE_P(value->f_c , tmp4);
    value->f_4 = tmp2;
    GT_STORE_P(value->f_8 , tmp3);
    return value;
}