/* GT PSP EBOOT 0x00209f10 - true tail call to 0x00209dc0. */
#include "g2m_b08.h"

u32 gen_tail_00209f10(void)
{
    return gen_tailcallee_00209f10_00209dc0(GT_LOAD_P(void, gen_ptr_004f2058));
}
