/* GT PSP EBOOT 0x0021fa80 - true tail call to 0x0021f95c. */
#include "gen_save_21.h"

/* j 0x21f95c; lw a0,0x14(a0): $f12 passes through, a0 becomes value->f_14 */
u32 gen_tail_0021fa80(GenTailObj_0021fa80 *value, float value_float)
{
    return gen_tailcallee_0021fa80_0021f95c(value_float, value->f_14);
}
