/* GT PSP EBOOT 0x0019eb44 - true tail call to 0x0019ea64. */
#include "g2m_b06.h"

u32 gen_tail_0019eb44(void)
{
    return gen_tailcallee_0019eb44_0019ea64(GT_LOAD_P(void, gen_ptr_004f0834));
}
