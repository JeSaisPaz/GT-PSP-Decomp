/* GT PSP EBOOT 0x0021fa88 - true tail call to 0x0021f964. */
#include "gen_save_21.h"

/* j 0x21f964; lw a0,0x14(a0): $f12 passes through, a0 becomes value->f_14 */
u32 gen_tail_0021fa88(GenTailObj_0021fa88 *value, float value_float)
{
    return gen_tailcallee_0021fa88_0021f964(value_float, value->f_14);
}
