/* GT PSP EBOOT 0x0021fa4c - true tail call to 0x0021f974. */
#include "gen_save_21.h"

/* j 0x21f974; lw a0,0x14(a0): $f12 passes through, a0 becomes value->f_14 */
u32 gen_tail_0021fa4c(GenTailObj_0021fa4c *value, float value_float)
{
    return gen_tailcallee_0021fa4c_0021f974(value_float, value->f_14);
}
