/* GT PSP EBOOT 0x000ecf1c - true tail call to 0x000ecf08. */
#include "r2_rem_ops.h"

void r2_rem_000ecf1c_op(void *value)
{
    (void)value;
    r2_tailcallee_000ecf1c_000ecf08(value);
    return;
}
