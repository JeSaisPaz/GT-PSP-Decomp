/* GT PSP EBOOT 0x0022e0b8 - true tail call to 0x0022dfd8. */
#include "g2m_b08.h"

u32 gen_tail_0022e0b8(void)
{
    return gen_tailcallee_0022e0b8_0022dfd8(GT_LOAD_P(void, gen_ptr_004f2684));
}
