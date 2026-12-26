/* GT PSP EBOOT 0x00330888 - true tail call to 0x00330748. */
#include "gen_bulk2_2c_retry.h"

void gen_tail_00330888(u32 value)
{
    (void)value;
    gen_tailcallee_00330888_00330748(value, 0u);
}
