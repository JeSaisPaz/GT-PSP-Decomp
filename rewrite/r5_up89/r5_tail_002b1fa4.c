/* GT PSP EBOOT 0x002b1fa4 - true tail call to 0x00435e0c. */
#include "r5_up89.h"

u32 r5_tail_002b1fa4(void *value)
{
    (void)value;
    return (u32) r5_tailcallee_002b1fa4_00435e0c(value);
}
