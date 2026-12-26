/* GT PSP EBOOT 0x00255a4c - true tail call to 0x0025596c. */
#include "g2m_b09.h"

u32 gen_tail_00255a4c(void)
{
    return gen_tailcallee_00255a4c_0025596c(GT_LOAD_P(void, gen_ptr_004f2e7c));
}
