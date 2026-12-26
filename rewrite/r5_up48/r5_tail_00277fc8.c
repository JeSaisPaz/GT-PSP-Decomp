/* GT PSP EBOOT 0x00277fc8 - true tail call to 0x00277f7c. */
#include "r5_up48.h"

u32 r5_tail_00277fc8(u32 value)
{
    (void)value;
    return r5_tailcallee_00277fc8_00277f7c(value);
}
