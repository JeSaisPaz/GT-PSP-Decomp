/* GT PSP EBOOT 0x001a0ad8 - true tail call to 0x001a0648. */
#include "g2m_b06.h"

u32 gen_tail_001a0ad8(void)
{
    return gen_tailcallee_001a0ad8_001a0648(GT_LOAD_P(void, gen_ptr_004f0860));
}
