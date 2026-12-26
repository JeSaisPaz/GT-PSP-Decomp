/* GT PSP EBOOT 0x002a8888 - true tail call to 0x002a87a8. */
#include "g2m_b10.h"

u32 gen_tail_002a8888(void)
{
    return gen_tailcallee_002a8888_002a87a8(GT_LOAD_P(void, gen_ptr_004fb86c));
}
