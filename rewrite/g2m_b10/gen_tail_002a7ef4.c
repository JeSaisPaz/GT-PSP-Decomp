/* GT PSP EBOOT 0x002a7ef4 - true tail call to 0x002a7e14. */
#include "g2m_b10.h"

u32 gen_tail_002a7ef4(void)
{
    return gen_tailcallee_002a7ef4_002a7e14(GT_LOAD_P(void, gen_ptr_004fb834));
}
