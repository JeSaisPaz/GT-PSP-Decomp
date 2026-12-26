/* GT PSP EBOOT 0x00285c90 - true tail call to 0x00285b78. */
#include "g2m_b10.h"

u32 gen_tail_00285c90(void)
{
    return gen_tailcallee_00285c90_00285b78(GT_LOAD_P(void, gen_ptr_004fb590));
}
