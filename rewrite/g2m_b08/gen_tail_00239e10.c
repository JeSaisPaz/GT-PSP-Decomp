/* GT PSP EBOOT 0x00239e10 - true tail call to 0x00239c54. */
#include "g2m_b08.h"

u32 gen_tail_00239e10(void)
{
    return gen_tailcallee_00239e10_00239c54(GT_LOAD_P(void, gen_ptr_004f27dc));
}
