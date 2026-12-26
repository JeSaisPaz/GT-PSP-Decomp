/* GT PSP EBOOT 0x0020240c - true tail call to 0x00202244. */
#include "g3_missing.h"

void gen_tail_0020240c(void)
{
    gen_tailcallee_0020240c_00202244(GT_LOAD_P(void, gen_ptr_004f1dc8));
}
