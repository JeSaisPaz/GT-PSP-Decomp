/* GT PSP EBOOT 0x00048f6c - true tail call to 0x00048db8. */
#include "g2m_b01.h"

u32 gen_tail_00048f6c(void)
{
    return gen_tailcallee_00048f6c_00048db8(GT_LOAD_P(void, gen_ptr_004decc4));
}
