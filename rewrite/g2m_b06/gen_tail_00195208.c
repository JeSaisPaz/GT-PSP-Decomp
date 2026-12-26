/* GT PSP EBOOT 0x00195208 - true tail call to 0x00194cf4. */
#include "g2m_b06.h"

u32 gen_tail_00195208(void)
{
    return gen_tailcallee_00195208_00194cf4(GT_LOAD_P(void, gen_ptr_004f0518));
}
