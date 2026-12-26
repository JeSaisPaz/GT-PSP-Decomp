/* GT PSP EBOOT 0x0026b4cc - true tail call to 0x0026b010. */
#include "g3_missing.h"

u32 gen_tail_0026b4cc(void)
{
    return gen_tailcallee_0026b4cc_0026b010(GT_LOAD_P(void, gen_ptr_004fb360));
}
