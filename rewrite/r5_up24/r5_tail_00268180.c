/* GT PSP EBOOT 0x00268180 - true tail call to 0x00373bf4. */
#include "r5_up24.h"

u32 r5_tail_00268180(GenTailObj_00268180 *value)
{
    (void)value;
    return (u32) r5_tailcallee_00268180_00373bf4(value->f_14);
}
