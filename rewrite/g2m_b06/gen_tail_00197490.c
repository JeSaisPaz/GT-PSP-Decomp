/* GT PSP EBOOT 0x00197490 - true tail call to 0x00197224. */
#include "g2m_b06.h"

u32 gen_tail_00197490(void)
{
    return gen_tailcallee_00197490_00197224(GT_LOAD_P(void, gen_ptr_004f0648));
}
