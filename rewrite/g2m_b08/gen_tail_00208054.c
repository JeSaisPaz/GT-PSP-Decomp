/* GT PSP EBOOT 0x00208054 - true tail call to 0x00207f5c. */
#include "g2m_b08.h"

u32 gen_tail_00208054(void)
{
    return gen_tailcallee_00208054_00207f5c(GT_LOAD_P(void, gen_ptr_004f1fd8));
}
