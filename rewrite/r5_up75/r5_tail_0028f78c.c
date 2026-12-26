/* GT PSP EBOOT 0x0028f78c - true tail call to 0x0028f704. */
#include "r5_up75.h"

void r5_tail_0028f78c(u32 value)
{
    (void)value;
    r5_tailcallee_0028f78c_0028f704(value);
    return;
}
