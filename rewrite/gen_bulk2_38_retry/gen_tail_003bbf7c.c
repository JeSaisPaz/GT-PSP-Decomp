/* GT PSP EBOOT 0x003bbf7c - true tail call to 0x003bbe68. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003bbf7c(GenTailObj_003bbf7c *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_003bbf7c_003bbe68(((void *)value + 152), value2);
}
