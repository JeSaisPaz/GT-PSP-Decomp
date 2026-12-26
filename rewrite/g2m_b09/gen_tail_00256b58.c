/* GT PSP EBOOT 0x00256b58 - true tail call to 0x00256a18. */
#include "g2m_b09.h"

u32 gen_tail_00256b58(void)
{
    return gen_tailcallee_00256b58_00256a18(GT_LOAD_P(void, gen_ptr_004f2ed0));
}
