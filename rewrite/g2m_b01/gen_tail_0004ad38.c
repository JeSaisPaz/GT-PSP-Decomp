/* GT PSP EBOOT 0x0004ad38 - true tail call to 0x0004a9d4. */
#include "g2m_b01.h"

u32 gen_tail_0004ad38(void)
{
    return gen_tailcallee_0004ad38_0004a9d4(GT_LOAD_P(void, gen_ptr_004dece0));
}
