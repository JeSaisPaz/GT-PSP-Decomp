/* GT PSP EBOOT 0x00112a24 - true tail call to 0x002ee0e8. */
#include "g2m_b04.h"

void *gen_tail_00112a24(void)
{
    GT_STORE_P(gen_ptr_004ee118 , gen_arru8_004bd730);
    return gen_tailcallee_00112a24_002ee0e8(gen_arru8_004ee118);
}
