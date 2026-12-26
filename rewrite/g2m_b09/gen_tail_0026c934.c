/* GT PSP EBOOT 0x0026c934 - true tail call to 0x0026c820. */
#include "g2m_b09.h"

u32 gen_tail_0026c934(void)
{
    return gen_tailcallee_0026c934_0026c820(GT_LOAD_P(void, gen_ptr_004fb37c));
}
