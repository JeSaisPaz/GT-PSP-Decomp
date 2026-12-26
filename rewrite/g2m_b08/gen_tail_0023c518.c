/* GT PSP EBOOT 0x0023c518 - true tail call to 0x0023c37c. */
#include "g2m_b08.h"

u32 gen_tail_0023c518(void)
{
    return gen_tailcallee_0023c518_0023c37c(GT_LOAD_P(void, gen_ptr_004f27f8));
}
