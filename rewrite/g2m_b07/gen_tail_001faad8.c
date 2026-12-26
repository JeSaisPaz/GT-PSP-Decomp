/* GT PSP EBOOT 0x001faad8 - true tail call to 0x001faa10. */
#include "g2m_b07.h"

void gen_tail_001faad8(void)
{
    gen_tailcallee_001faad8_001faa10(GT_LOAD_P(void, gen_ptr_004f1c08));
}
