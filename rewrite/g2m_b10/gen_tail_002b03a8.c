/* GT PSP EBOOT 0x002b03a8 - true tail call to 0x002b0248. */
#include "g2m_b10.h"

u32 gen_tail_002b03a8(void)
{
    return gen_tailcallee_002b03a8_002b0248(GT_LOAD_P(void, gen_ptr_004fb90c));
}
