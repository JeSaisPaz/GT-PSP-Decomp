/* GT PSP EBOOT 0x0027d508 - replace holder with fresh object from make 0x0027d3f4. */
#include "c2_factories.h"

u32 c2_factory_assign_make_0027d508(C2FactorySlot *out)
{
    C2FactorySlot tmp;
    c2_factory_callee_0027d3f4(&tmp);
    if (out != &tmp)
        c2_factory_callee_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return c2_factory_callee_002579ec(&tmp);
}
