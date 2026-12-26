/* GT PSP EBOOT 0x003ecb18 - true tail call to 0x001919d4. */
#include "g2m_b15.h"

void *gen_tail_003ecb18(GenTailObj_003ecb18 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003ecb18_001919d4(((void *)value + -56)));
}
