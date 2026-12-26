/* GT PSP EBOOT 0x00205268 - true tail call to 0x00204f7c. */
#include "g2m_b08.h"

u32 gen_tail_00205268(void)
{
    return gen_tailcallee_00205268_00204f7c(GT_LOAD_P(void, gen_ptr_004f1e44));
}
