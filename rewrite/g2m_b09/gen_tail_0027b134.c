/* GT PSP EBOOT 0x0027b134 - true tail call to 0x0027af54. */
#include "g2m_b09.h"

u32 gen_tail_0027b134(void)
{
    return gen_tailcallee_0027b134_0027af54(GT_LOAD_P(void, gen_ptr_004fb448));
}
