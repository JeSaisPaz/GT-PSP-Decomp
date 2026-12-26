/* GT PSP EBOOT 0x001969e4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

void r8u_fn_001969e4(R8uV001969e4_0 * value, R8uV001969e4_1 * other, R8uV001969e4_1 * third, R8uV001969e4_1 * fourth, R8uV001969e4_1 * arg_ptr_4)
{
    if (other != 0) {
        other->f_0 = (s32)value->f_120;
    }
    if (third != 0) {
        third->f_0 = (s32)value->f_122;
    }
    if (fourth != 0) {
        fourth->f_0 = (s32)value->f_124;
    }
    if (arg_ptr_4 != 0) {
        arg_ptr_4->f_0 = (s32)value->f_126;
    }
    return;
}