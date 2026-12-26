/* GT PSP EBOOT 0x0000bbf4 - true tail call to 0x0000ba20. */
#include "g2m_b00.h"

u32 gen_tail_0000bbf4(void)
{
    return gen_tailcallee_0000bbf4_0000ba20(GT_LOAD_P(void, gen_ptr_004de9e8));
}
