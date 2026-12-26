/* GT PSP EBOOT 0x0023e364 - true tail call to 0x0023e21c. */
#include "g2m_b08.h"

u32 gen_tail_0023e364(void)
{
    return gen_tailcallee_0023e364_0023e21c(GT_LOAD_P(void, gen_ptr_004f2860));
}
