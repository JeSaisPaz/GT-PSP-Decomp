/* GT PSP EBOOT 0x0024ed30 - true tail call to 0x0024ec1c. */
#include "g2m_b09.h"

u32 gen_tail_0024ed30(void)
{
    return gen_tailcallee_0024ed30_0024ec1c(GT_LOAD_P(void, gen_ptr_004f2db0));
}
