/* GT PSP EBOOT 0x0021fa3c - true tail call to 0x0021f944. */
#include "gen_save_21.h"

/* j 0x21f944; lw a0,0x14(a0): $f12 passes through, a0 becomes value->f_14 */
u32 gen_tail_0021fa3c(GenTailObj_0021fa3c *value, float value_float)
{
    return gen_tailcallee_0021fa3c_0021f944(value_float, value->f_14);
}
