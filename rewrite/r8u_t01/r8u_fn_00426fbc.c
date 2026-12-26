/* GT PSP EBOOT 0x00426fbc - translated from EBOOT decompilation */
#include "r8u_t01.h"

void * r8u_fn_00426fbc(R8uV00426fbc_1 * value, R8uV00426fbc_2 * other)
{
    R8uV00426fbc_0 * tmp;
    R8uV00426fbc_0 * tmp2;
    R8uV00426fbc_0 * tmp3;
    R8uV00426fbc_0 * tmp4;

    tmp3 = (void *)(((u8 *)value)+ 4);
    tmp4 = tmp3;
    if (GT_LOAD_P(R8uV00426fbc_0, value->f_8) != 0) {
        tmp2 = GT_LOAD_P(R8uV00426fbc_0, value->f_8);
        do {
            if (tmp2->f_10 < other->f_0) {
                tmp = GT_LOAD_P(R8uV00426fbc_0, tmp2->f_c);
            }  else {
                tmp = GT_LOAD_P(R8uV00426fbc_0, tmp2->f_8);
                tmp4 = tmp2;
            }
            tmp2 = tmp;
        }  while (tmp != 0);
    }
    if ((tmp4 != tmp3) && (tmp4->f_10 <= other->f_0)) {
        tmp3 = tmp4;
    }
    return tmp3;
}