/* GT PSP EBOOT 0x00191894 - true tail call to 0x00191794. */
#include "g2m_b06.h"

u32 gen_tail_00191894(void)
{
    return gen_tailcallee_00191894_00191794(GT_LOAD_P(void, gen_ptr_004f04bc));
}
