/* GT PSP EBOOT 0x0042709c - translated from EBOOT decompilation */
#include "r8u_t01.h"

void * r8u_fn_0042709c(R8uV0042709c_1 * value, R8uV0042709c_2 * other)
{
    R8uV0042709c_0 * tmp;
    R8uV0042709c_0 * tmp2;
    R8uV0042709c_0 * tmp3;

    tmp3 = (void *)(((u8 *)value)+ 4);
    if (GT_LOAD_P(R8uV0042709c_0, value->f_8) != 0) {
        tmp2 = GT_LOAD_P(R8uV0042709c_0, value->f_8);
        do {
            if (other->f_0 < tmp2->f_10) {
                tmp = GT_LOAD_P(R8uV0042709c_0, tmp2->f_8);
                tmp3 = tmp2;
            }  else {
                tmp = GT_LOAD_P(R8uV0042709c_0, tmp2->f_c);
            }
            tmp2 = tmp;
        }  while (tmp != 0);
    }
    return tmp3;
}