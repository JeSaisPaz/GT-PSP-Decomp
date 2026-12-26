/* GT PSP EBOOT 0x0024fea4 - true tail call to 0x0024fd4c. */
#include "g2m_b09.h"

u32 gen_tail_0024fea4(void)
{
    return gen_tailcallee_0024fea4_0024fd4c(GT_LOAD_P(void, gen_ptr_004f2dcc));
}
