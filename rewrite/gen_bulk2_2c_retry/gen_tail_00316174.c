/* GT PSP EBOOT 0x00316174 - true tail call to 0x0031616c. */
#include "gen_bulk2_2c_retry.h"

u32 gen_tail_00316174(GenTailObj_00316174 *value)
{
    (void)value;
    return gen_tailcallee_00316174_0031616c(((void *)value + 16));
}
