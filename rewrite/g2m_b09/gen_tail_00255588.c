/* GT PSP EBOOT 0x00255588 - true tail call to 0x002554a8. */
#include "g2m_b09.h"

u32 gen_tail_00255588(void)
{
    return gen_tailcallee_00255588_002554a8(GT_LOAD_P(void, gen_ptr_004f2e60));
}
