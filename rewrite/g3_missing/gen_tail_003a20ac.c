/* GT PSP EBOOT 0x003a20ac - true tail call to 0x00081558. */
#include "g3_missing.h"

u32 gen_tail_003a20ac(u32 value)
{
    (void)value;
    return gen_tailcallee_003a20ac_00081558(value);
}
