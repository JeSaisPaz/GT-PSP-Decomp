/* GT PSP EBOOT 0x00294188 - true tail call to 0x00293ff8. */
#include "g2m_b10.h"

void gen_tail_00294188(void)
{
    gen_tailcallee_00294188_00293ff8(GT_LOAD_P(void, gen_ptr_004fb6a4));
}
