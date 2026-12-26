/* GT PSP EBOOT 0x001deda4 - true tail call to 0x001de860. */
#include "g2m_b07.h"

u32 gen_tail_001deda4(void)
{
    return gen_tailcallee_001deda4_001de860(GT_LOAD_P(void, gen_ptr_004f1474));
}
