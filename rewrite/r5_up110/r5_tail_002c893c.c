/* GT PSP EBOOT 0x002c893c - true tail call to 0x002c88f0. */
#include "r5_up110.h"

u32 r5_tail_002c893c(GenTailObj_002c893c *source)
{
    (void)source;
    return r5_tailcallee_002c893c_002c88f0(source->f_0);
}
