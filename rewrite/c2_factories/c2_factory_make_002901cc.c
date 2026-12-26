/* GT PSP EBOOT 0x002901cc - allocate 40/4, construct, then hand out to caller. */
#include "c2_factories.h"

u32 c2_factory_make_002901cc(C2FactorySlot *out)
{
    u8 *obj = c2_factory_callee_00257c20(40u, 4u);
    c2_factory_callee_0029002c(obj);
    C2FactorySlot slot;
    GT_STORE_P(slot.value , obj);
    return c2_factory_callee_0026de10(out, &slot);
}
