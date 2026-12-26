/* GT PSP EBOOT 0x000c6668 - true tail call to 0x002ee0e8. */
#include "g2m_b03.h"

void *gen_tail_000c6668(void)
{
    GT_STORE_P(gen_ptr_004e2e00 , gen_arru8_004bd730);
    return gen_tailcallee_000c6668_002ee0e8(gen_arru8_004e2e00);
}
