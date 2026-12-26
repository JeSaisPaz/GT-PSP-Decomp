/* GT PSP EBOOT 0x00230d28 - true tail call to 0x00230bac. */
#include "g2m_b08.h"

u32 gen_tail_00230d28(void)
{
    return gen_tailcallee_00230d28_00230bac(GT_LOAD_P(void, gen_ptr_004f26d8));
}
