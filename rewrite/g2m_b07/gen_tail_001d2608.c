/* GT PSP EBOOT 0x001d2608 - true tail call to 0x001d24b8. */
#include "g2m_b07.h"

u32 gen_tail_001d2608(void)
{
    return gen_tailcallee_001d2608_001d24b8(GT_LOAD_P(void, gen_ptr_004f11c4));
}
