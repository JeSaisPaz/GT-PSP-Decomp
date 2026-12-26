/* GT PSP EBOOT 0x002378b8 - true tail call to 0x002375cc. */
#include "g2m_b08.h"

u32 gen_tail_002378b8(void)
{
    return gen_tailcallee_002378b8_002375cc(GT_LOAD_P(void, gen_ptr_004f27a0));
}
