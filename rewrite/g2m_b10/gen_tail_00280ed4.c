/* GT PSP EBOOT 0x00280ed4 - true tail call to 0x00280df0. */
#include "g2m_b10.h"

u32 gen_tail_00280ed4(void)
{
    return gen_tailcallee_00280ed4_00280df0(GT_LOAD_P(void, gen_ptr_004fb500));
}
