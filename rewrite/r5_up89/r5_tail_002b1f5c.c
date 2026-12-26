/* GT PSP EBOOT 0x002b1f5c - true tail call to 0x00435c2c. */
#include "r5_up89.h"

u32 r5_tail_002b1f5c(void *value)
{
    (void)value;
    return (u32) r5_tailcallee_002b1f5c_00435c2c(value);
}
