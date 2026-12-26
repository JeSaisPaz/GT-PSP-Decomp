/* GT PSP EBOOT 0x0027d3f4 - allocate 52/4, construct, then hand out to caller. */
#include "c2_factories.h"

u32 c2_factory_make_0027d3f4(C2FactorySlot *out)
{
    u8 *obj = c2_factory_callee_00257c20(52u, 4u);
    c2_factory_callee_0027d380(obj);
    C2FactorySlot slot;
    GT_STORE_P(slot.value , obj);
    return c2_factory_callee_00272ab4(out, &slot);
}
