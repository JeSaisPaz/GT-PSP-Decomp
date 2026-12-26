/* GT PSP EBOOT 0x00275aac - replace holder with fresh object from make 0x002862dc. */
#include "c2_factories.h"

u32 c2_factory_assign_make_00275aac(C2FactorySlot *out, u32 value2, u32 value3)
{
    C2FactorySlot tmp;
    c2_factory_callee_002862dc(&tmp, value2, value3);
    if (out != &tmp)
        c2_factory_callee_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return c2_factory_callee_002579ec(&tmp);
}
