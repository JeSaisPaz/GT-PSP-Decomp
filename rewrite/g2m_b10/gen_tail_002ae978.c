/* GT PSP EBOOT 0x002ae978 - true tail call to 0x002ae7d8. */
#include "g2m_b10.h"

void gen_tail_002ae978(void)
{
    gen_tailcallee_002ae978_002ae7d8(GT_LOAD_P(void, gen_ptr_004fb8d0));
}
