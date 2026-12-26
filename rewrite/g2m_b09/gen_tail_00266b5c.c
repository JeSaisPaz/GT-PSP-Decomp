/* GT PSP EBOOT 0x00266b5c - true tail call to 0x0026694c. */
#include "g2m_b09.h"

u32 gen_tail_00266b5c(void)
{
    return gen_tailcallee_00266b5c_0026694c(GT_LOAD_P(void, gen_ptr_004fb320));
}
