/* GT PSP EBOOT 0x00198650 - true tail call to 0x00198558. */
#include "g2m_b06.h"

u32 gen_tail_00198650(void)
{
    return gen_tailcallee_00198650_00198558(GT_LOAD_P(void, gen_ptr_004f06e0));
}
