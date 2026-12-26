/* GT PSP EBOOT 0x0040b104 - true tail call to 0x001fbf6c. */
#include "g2m_b16.h"

void *gen_tail_0040b104(GenTailObj_0040b104 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_0040b104_001fbf6c(((void *)value + -56)));
}
