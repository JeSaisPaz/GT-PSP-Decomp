/* GT PSP EBOOT 0x00196c9c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

void r8u_fn_00196c9c(R8uV00196c9c_0 * value, s32 value2, s32 value3, s32 value4, s32 value5)
{
    if ((-1 < value2) && (value2 != value->f_120)) {
        value->f_120 = (short)value2;
        value->f_e4 = value->f_e4 | 8;
    }
    if ((-1 < value3) && (value3 != value->f_122)) {
        value->f_122 = (short)value3;
        value->f_e4 = value->f_e4 | 8;
    }
    if ((-1 < value4) && (value4 != value->f_124)) {
        value->f_124 = (short)value4;
        value->f_e4 = value->f_e4 | 8;
    }
    if ((-1 < value5) && (value5 != value->f_126)) {
        value->f_126 = (short)value5;
        value->f_e4 = value->f_e4 | 8;
    }
    return;
}