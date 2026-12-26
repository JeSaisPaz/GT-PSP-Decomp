/* GT PSP EBOOT 0x003ec928 - true tail call to 0x0018bf88. */
#include "g2m_b15.h"

void *gen_tail_003ec928(GenTailObj_003ec928 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003ec928_0018bf88(((void *)value + -56)));
}
