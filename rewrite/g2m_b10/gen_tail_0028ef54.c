/* GT PSP EBOOT 0x0028ef54 - true tail call to 0x0028edf8. */
#include "g2m_b10.h"

u32 gen_tail_0028ef54(void)
{
    return gen_tailcallee_0028ef54_0028edf8(GT_LOAD_P(void, gen_ptr_004fb628));
}
