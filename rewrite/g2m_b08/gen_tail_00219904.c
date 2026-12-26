/* GT PSP EBOOT 0x00219904 - true tail call to 0x00219728. */
#include "g2m_b08.h"

u32 gen_tail_00219904(void)
{
    return gen_tailcallee_00219904_00219728(GT_LOAD_P(void, gen_ptr_004f2460));
}
