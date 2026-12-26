/* GT PSP EBOOT 0x003e8ea4 - true tail call to 0x00171270. */
#include "gen_bulk2_3d_retry.h"

void *gen_tail_003e8ea4(GenTailObj_003e8ea4 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003e8ea4_00171270(((void *)value + -56)));
}
