/* GT PSP EBOOT 0x00208418 - true tail call to 0x00208338. */
#include "g2m_b08.h"

u32 gen_tail_00208418(void)
{
    return gen_tailcallee_00208418_00208338(GT_LOAD_P(void, gen_ptr_004f1ff4));
}
