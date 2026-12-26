/* GT PSP EBOOT 0x00267154 - true tail call to 0x00267044. */
#include "g2m_b09.h"

u32 gen_tail_00267154(void)
{
    return gen_tailcallee_00267154_00267044(GT_LOAD_P(void, gen_ptr_004fb33c));
}
