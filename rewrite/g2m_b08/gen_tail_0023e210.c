/* GT PSP EBOOT 0x0023e210 - true tail call to 0x0023e028. */
#include "g2m_b08.h"

u32 gen_tail_0023e210(void)
{
    return gen_tailcallee_0023e210_0023e028(GT_LOAD_P(void, gen_ptr_004f2878));
}
