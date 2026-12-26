/* GT PSP EBOOT 0x002af15c - true tail call to 0x002af034. */
#include "g2m_b10.h"

u32 gen_tail_002af15c(void)
{
    return gen_tailcallee_002af15c_002af034(GT_LOAD_P(void, gen_ptr_004fb8ec));
}
