/* GT PSP EBOOT 0x00233ad8 - true tail call to 0x00233998. */
#include "g2m_b08.h"

u32 gen_tail_00233ad8(void)
{
    return gen_tailcallee_00233ad8_00233998(GT_LOAD_P(void, gen_ptr_004f272c));
}
