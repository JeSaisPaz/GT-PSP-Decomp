/* GT PSP EBOOT 0x0020ddfc - true tail call to 0x0020dd04. */
#include "g2m_b08.h"

u32 gen_tail_0020ddfc(void)
{
    return gen_tailcallee_0020ddfc_0020dd04(GT_LOAD_P(void, gen_ptr_004f21ec));
}
