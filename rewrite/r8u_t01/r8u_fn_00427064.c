/* GT PSP EBOOT 0x00427064 - translated from EBOOT decompilation */
#include "r8u_t01.h"

void * r8u_fn_00427064(R8uV00427064_1 * value, R8uV00427064_2 * other)
{
    R8uV00427064_0 * tmp;
    R8uV00427064_0 * tmp2;
    R8uV00427064_0 * tmp3;

    tmp3 = (void *)(((u8 *)value)+ 4);
    if (GT_LOAD_P(R8uV00427064_0, value->f_8) != 0) {
        tmp2 = GT_LOAD_P(R8uV00427064_0, value->f_8);
        do {
            if (tmp2->f_10 < other->f_0) {
                tmp = GT_LOAD_P(R8uV00427064_0, tmp2->f_c);
            }  else {
                tmp = GT_LOAD_P(R8uV00427064_0, tmp2->f_8);
                tmp3 = tmp2;
            }
            tmp2 = tmp;
        }  while (tmp != 0);
    }
    return tmp3;
}