/* GT PSP EBOOT 0x001c6f80 - true tail call to 0x001c6ea0. */
#include "g2m_b07.h"

u32 gen_tail_001c6f80(void)
{
    return gen_tailcallee_001c6f80_001c6ea0(GT_LOAD_P(void, gen_ptr_004f0ee4));
}
