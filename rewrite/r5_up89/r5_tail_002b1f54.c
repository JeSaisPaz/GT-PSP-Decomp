/* GT PSP EBOOT 0x002b1f54 - true tail call to 0x00435bb4. */
#include "r5_up89.h"

u32 r5_tail_002b1f54(void *value)
{
    (void)value;
    return r5_tailcallee_002b1f54_00435bb4(value);
}
