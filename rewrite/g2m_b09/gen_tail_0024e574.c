/* GT PSP EBOOT 0x0024e574 - true tail call to 0x0024e494. */
#include "g2m_b09.h"

u32 gen_tail_0024e574(void)
{
    return gen_tailcallee_0024e574_0024e494(GT_LOAD_P(void, gen_ptr_004f2d94));
}
