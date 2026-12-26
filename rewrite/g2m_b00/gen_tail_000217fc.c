/* GT PSP EBOOT 0x000217fc - true tail call to 0x0002106c. */
#include "g2m_b00.h"

u32 gen_tail_000217fc(void)
{
    return gen_tailcallee_000217fc_0002106c(GT_LOAD_P(void, gen_ptr_004deb34));
}
