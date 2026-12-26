/* GT PSP EBOOT 0x002186f8 - true tail call to 0x002185cc. */
#include "g2m_b08.h"

u32 gen_tail_002186f8(void)
{
    return gen_tailcallee_002186f8_002185cc(GT_LOAD_P(void, gen_ptr_004f2444));
}
