/* GT PSP EBOOT 0x001e54f8 - true tail call to 0x001e4cf4. */
#include "g2m_b07.h"

u32 gen_tail_001e54f8(void)
{
    return gen_tailcallee_001e54f8_001e4cf4(GT_LOAD_P(void, gen_ptr_004f164c));
}
