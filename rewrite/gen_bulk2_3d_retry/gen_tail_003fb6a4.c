/* GT PSP EBOOT 0x003fb6a4 - true tail call to 0x001b8c58. */
#include "gen_bulk2_3d_retry.h"

void *gen_tail_003fb6a4(GenTailObj_003fb6a4 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003fb6a4_001b8c58(((void *)value + -56)));
}
