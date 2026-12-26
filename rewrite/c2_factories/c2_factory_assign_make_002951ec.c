/* GT PSP EBOOT 0x002951ec - replace holder with fresh object from make 0x00294a70. */
#include "c2_factories.h"

u32 c2_factory_assign_make_002951ec(C2FactorySlot *out)
{
    C2FactorySlot tmp;
    c2_factory_callee_00294a70(&tmp);
    if (out != &tmp)
        c2_factory_callee_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return c2_factory_callee_002579ec(&tmp);
}
