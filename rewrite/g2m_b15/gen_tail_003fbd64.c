/* GT PSP EBOOT 0x003fbd64 - true tail call to 0x001bc63c. */
#include "g2m_b15.h"

void *gen_tail_003fbd64(GenTailObj_003fbd64 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003fbd64_001bc63c(((void *)value + -56)));
}
