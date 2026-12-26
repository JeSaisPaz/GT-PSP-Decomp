/* GT PSP EBOOT 0x0029021c - replace holder with fresh object from make 0x002901cc. */
#include "c2_factories.h"

u32 c2_factory_assign_make_0029021c(C2FactorySlot *out)
{
    C2FactorySlot tmp;
    c2_factory_callee_002901cc(&tmp);
    if (out != &tmp)
        c2_factory_callee_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return c2_factory_callee_002579ec(&tmp);
}
