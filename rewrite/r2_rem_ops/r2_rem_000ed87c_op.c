/* GT PSP EBOOT 0x000ed87c - true tail call to 0x000ed588. */
#include "r2_rem_ops.h"

void r2_rem_000ed87c_op(void *value, void *value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    r2_tailcallee_000ed87c_000ed588(((void *)value + 20), value2, value3);
    return;
}
