/* GT PSP EBOOT 0x00239388 - true tail call to 0x002391d0. */
#include "g2m_b08.h"

u32 gen_tail_00239388(void)
{
    return gen_tailcallee_00239388_002391d0(GT_LOAD_P(void, gen_ptr_004f27bc));
}
