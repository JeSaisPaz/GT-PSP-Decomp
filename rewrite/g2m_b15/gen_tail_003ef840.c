/* GT PSP EBOOT 0x003ef840 - true tail call to 0x00197180. */
#include "g2m_b15.h"

void *gen_tail_003ef840(GenTailObj_003ef840 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003ef840_00197180(((void *)value + -56)));
}
