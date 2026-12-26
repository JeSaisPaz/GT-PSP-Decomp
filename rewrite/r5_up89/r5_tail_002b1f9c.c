/* GT PSP EBOOT 0x002b1f9c - true tail call to 0x00435d94. */
#include "r5_up89.h"

u32 r5_tail_002b1f9c(void *value)
{
    (void)value;
    return r5_tailcallee_002b1f9c_00435d94(value);
}
