/* GT PSP EBOOT 0x00281cdc - replace holder with fresh object from make 0x00281c88. */
#include "c2_factories.h"

u32 c2_factory_assign_make_00281cdc(C2FactorySlot *out)
{
    C2FactorySlot tmp;
    c2_factory_callee_00281c88(&tmp);
    if (out != &tmp)
        c2_factory_callee_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return c2_factory_callee_002579ec(&tmp);
}
