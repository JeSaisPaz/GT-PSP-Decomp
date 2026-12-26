/* GT PSP EBOOT 0x00291a1c - true tail call to 0x002917c4. */
#include "g2m_b10.h"

u32 gen_tail_00291a1c(void)
{
    return gen_tailcallee_00291a1c_002917c4(GT_LOAD_P(void, gen_ptr_004fb664));
}
