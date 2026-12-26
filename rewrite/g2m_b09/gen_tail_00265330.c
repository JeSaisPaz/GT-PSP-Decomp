/* GT PSP EBOOT 0x00265330 - true tail call to 0x00265208. */
#include "g2m_b09.h"

u32 gen_tail_00265330(void)
{
    return gen_tailcallee_00265330_00265208(GT_LOAD_P(void, gen_ptr_004fb304));
}
