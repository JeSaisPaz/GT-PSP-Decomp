/* GT PSP EBOOT 0x0026e4a8 - true tail call to 0x0026e364. */
#include "g2m_b09.h"

u32 gen_tail_0026e4a8(void)
{
    return gen_tailcallee_0026e4a8_0026e364(GT_LOAD_P(void, gen_ptr_004fb3b4));
}
