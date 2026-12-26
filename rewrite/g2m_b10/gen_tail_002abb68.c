/* GT PSP EBOOT 0x002abb68 - true tail call to 0x002ab9c8. */
#include "g2m_b10.h"

u32 gen_tail_002abb68(void)
{
    return gen_tailcallee_002abb68_002ab9c8(GT_LOAD_P(void, gen_ptr_004fb898));
}
