/* GT PSP EBOOT 0x00008578 - true tail call to 0x000083a8. */
#include "g2m_b00.h"

u32 gen_tail_00008578(void)
{
    return gen_tailcallee_00008578_000083a8(GT_LOAD_P(void, gen_ptr_004de994));
}
