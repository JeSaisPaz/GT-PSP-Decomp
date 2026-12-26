/* GT PSP EBOOT 0x00280c80 - true tail call to 0x00280b28. */
#include "g2m_b10.h"

u32 gen_tail_00280c80(void)
{
    return gen_tailcallee_00280c80_00280b28(GT_LOAD_P(void, gen_ptr_004fb4e4));
}
