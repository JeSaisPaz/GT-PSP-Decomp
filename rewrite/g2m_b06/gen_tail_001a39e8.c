/* GT PSP EBOOT 0x001a39e8 - true tail call to 0x001a36a4. */
#include "g2m_b06.h"

void gen_tail_001a39e8(void)
{
    gen_tailcallee_001a39e8_001a36a4(GT_LOAD_P(void, gen_ptr_004f098c));
}
