/* GT PSP EBOOT 0x000c181c - true tail call to 0x000c15c4. */
#include "r2_rem_ops.h"

u32 r2_rem_000c181c_op(GenTailObj_000c181c *value)
{
    (void)value;
    return r2_tailcallee_000c181c_000c15c4((u32)(value->f_4));
}
