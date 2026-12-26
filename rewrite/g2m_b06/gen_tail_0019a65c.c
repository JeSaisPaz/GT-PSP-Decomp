/* GT PSP EBOOT 0x0019a65c - true tail call to 0x0019a370. */
#include "g2m_b06.h"

u32 gen_tail_0019a65c(void)
{
    return gen_tailcallee_0019a65c_0019a370(GT_LOAD_P(void, gen_ptr_004f070c));
}
