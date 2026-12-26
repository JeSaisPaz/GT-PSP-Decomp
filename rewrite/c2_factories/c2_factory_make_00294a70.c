/* GT PSP EBOOT 0x00294a70 - allocate 36/4, construct, then hand out to caller. */
#include "c2_factories.h"

u32 c2_factory_make_00294a70(C2FactorySlot *out)
{
    u8 *obj = c2_factory_callee_00257c20(36u, 4u);
    c2_factory_callee_00294a2c(obj);
    C2FactorySlot slot;
    GT_STORE_P(slot.value , obj);
    return c2_factory_callee_00272ab4(out, &slot);
}
