/* GT PSP EBOOT 0x00400fe4 - true tail call to 0x001d4eb8. */
#include "gen_bulk2_3d_retry.h"

void *gen_tail_00400fe4(GenTailObj_00400fe4 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_00400fe4_001d4eb8(((void *)value + -56)));
}
