/* GT PSP EBOOT 0x001faf64 - true tail call to 0x001fae9c. */
#include "g2m_b07.h"

void gen_tail_001faf64(void)
{
    gen_tailcallee_001faf64_001fae9c(GT_LOAD_P(void, gen_ptr_004f1c44));
}
