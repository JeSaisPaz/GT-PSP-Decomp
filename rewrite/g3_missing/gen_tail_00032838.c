/* GT PSP EBOOT 0x00032838 - true tail call to 0x00032544. */
#include "g3_missing.h"

u32 gen_tail_00032838(void)
{
    return gen_tailcallee_00032838_00032544(GT_LOAD_P(void, gen_ptr_004debc4));
}
