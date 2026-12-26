/* GT PSP EBOOT 0x001f5164 - true tail call to 0x001f4f9c. */
#include "g3_missing.h"

void gen_tail_001f5164(void)
{
    gen_tailcallee_001f5164_001f4f9c(GT_LOAD_P(void, gen_ptr_004f1ab0));
}
