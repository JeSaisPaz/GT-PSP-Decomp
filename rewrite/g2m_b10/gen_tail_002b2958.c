/* GT PSP EBOOT 0x002b2958 - true tail call to 0x002b2654. */
#include "g2m_b10.h"

u32 gen_tail_002b2958(void)
{
    return gen_tailcallee_002b2958_002b2654(GT_LOAD_P(void, gen_ptr_004fb964));
}
