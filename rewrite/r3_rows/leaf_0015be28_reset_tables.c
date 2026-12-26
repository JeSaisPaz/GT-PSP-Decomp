/* GT PSP EBOOT 0x0015BE28 - reset the timer tables, setup table and fraction table. */
#include "r3_rows.h"

void leaf_0015be28_reset_tables(R3SetupTable *self)
{
    r3_fn_0014019c();
    if (self != 0)
        r3_fn_0015be5c(self);
    r3_fn_0014b438();
}
