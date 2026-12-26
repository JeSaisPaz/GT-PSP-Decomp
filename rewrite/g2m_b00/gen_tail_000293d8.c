/* GT PSP EBOOT 0x000293d8 - true tail call to 0x000282a8. */
#include "g2m_b00.h"

u32 gen_tail_000293d8(void)
{
    return gen_tailcallee_000293d8_000282a8(GT_LOAD_P(void, gen_ptr_004deb54));
}
