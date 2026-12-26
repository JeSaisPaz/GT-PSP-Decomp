/* GT PSP EBOOT 0x00283678 - true tail call to 0x00283558. */
#include "g2m_b10.h"

u32 gen_tail_00283678(void)
{
    return gen_tailcallee_00283678_00283558(GT_LOAD_P(void, gen_ptr_004fb53c));
}
