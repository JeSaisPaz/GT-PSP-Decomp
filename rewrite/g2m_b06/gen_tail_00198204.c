/* GT PSP EBOOT 0x00198204 - true tail call to 0x001980c4. */
#include "g2m_b06.h"

u32 gen_tail_00198204(void)
{
    return gen_tailcallee_00198204_001980c4(GT_LOAD_P(void, gen_ptr_004f06c4));
}
