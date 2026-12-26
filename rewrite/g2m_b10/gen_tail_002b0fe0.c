/* GT PSP EBOOT 0x002b0fe0 - true tail call to 0x002b0ee8. */
#include "g2m_b10.h"

u32 gen_tail_002b0fe0(void)
{
    return gen_tailcallee_002b0fe0_002b0ee8(GT_LOAD_P(void, gen_ptr_004fb928));
}
