/* GT PSP EBOOT 0x001a4a78 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_001a4a68(u32 p0);

void r8u_fn_001a4a78(u32 value, R8uV001a4a78_0 * other, R8uV001a4a78_0 * third)
{
    R8uV001a4a78_2 * ptr = 0;

    ptr = (void *)r8u_call_001a4a68(value);
    if (other->f_0 < ptr->f_0) {
        other->f_0 = ptr->f_0;
    }
    if (third->f_0 < ptr->f_4) {
        third->f_0 = ptr->f_4;
    }
    if (ptr->f_0 + ptr->f_8 < other->f_0) {
        other->f_0 = ptr->f_0 + ptr->f_8;
    }
    if (ptr->f_4 + ptr->f_c < third->f_0) {
        third->f_0 = ptr->f_4 + ptr->f_c;
    }
    return;
}