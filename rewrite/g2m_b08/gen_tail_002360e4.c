/* GT PSP EBOOT 0x002360e4 - true tail call to 0x00235fa4. */
#include "g2m_b08.h"

u32 gen_tail_002360e4(void)
{
    return gen_tailcallee_002360e4_00235fa4(GT_LOAD_P(void, gen_ptr_004f2784));
}
