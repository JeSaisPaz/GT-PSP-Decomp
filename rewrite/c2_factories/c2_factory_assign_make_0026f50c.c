/* GT PSP EBOOT 0x0026f50c - replace holder with fresh object from make 0x0026f4b8. */
#include "c2_factories.h"

u32 c2_factory_assign_make_0026f50c(C2FactorySlot *out)
{
    C2FactorySlot tmp;
    c2_factory_callee_0026f4b8(&tmp);
    if (out != &tmp)
        c2_factory_callee_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return c2_factory_callee_002579ec(&tmp);
}
