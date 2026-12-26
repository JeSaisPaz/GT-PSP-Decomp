/* GT PSP EBOOT 0x0021fa90 - true tail call to 0x0021f96c. */
#include "gen_save_21.h"

/* j 0x21f96c; lw a0,0x14(a0): $f12 passes through, a0 becomes value->f_14 */
u32 gen_tail_0021fa90(GenTailObj_0021fa90 *value, float value_float)
{
    return gen_tailcallee_0021fa90_0021f96c(value_float, value->f_14);
}
