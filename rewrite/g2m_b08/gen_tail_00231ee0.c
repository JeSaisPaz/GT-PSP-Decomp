/* GT PSP EBOOT 0x00231ee0 - true tail call to 0x00231c30. */
#include "g2m_b08.h"

u32 gen_tail_00231ee0(void)
{
    return gen_tailcallee_00231ee0_00231c30(GT_LOAD_P(void, gen_ptr_004f26f4));
}
