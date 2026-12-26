/* GT PSP EBOOT 0x00035fd0 - true tail call to 0x00035d78. */
#include "g2m_b00.h"

u32 gen_tail_00035fd0(void)
{
    return gen_tailcallee_00035fd0_00035d78(GT_LOAD_P(void, gen_ptr_004dec14));
}
