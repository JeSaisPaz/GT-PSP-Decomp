/* GT PSP EBOOT 0x002202ec - true tail call to 0x00220038. */
#include "g2m_b08.h"

u32 gen_tail_002202ec(void)
{
    return gen_tailcallee_002202ec_00220038(GT_LOAD_P(void, gen_ptr_004f24e8));
}
