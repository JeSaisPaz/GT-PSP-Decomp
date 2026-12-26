/* GT PSP EBOOT 0x001220f4 - true tail call to 0x0012379c. */
#include "gen_r2_sample.h"

u32 gen_tail_001220f4(GenTailObj_001220f4 *value)
{
    (void)value;
    return gen_tailcallee_001220f4_0012379c(value->f_1e0);
}
