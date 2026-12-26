/* GT PSP EBOOT 0x0022dcb0 - true tail call to 0x0022db54. */
#include "g2m_b08.h"

u32 gen_tail_0022dcb0(void)
{
    return gen_tailcallee_0022dcb0_0022db54(GT_LOAD_P(void, gen_ptr_004f2668));
}
