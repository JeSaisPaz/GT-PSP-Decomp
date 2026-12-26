/* GT PSP EBOOT 0x0043b108 - r8 static guard 0043b108 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_0043b108(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573278;
    if (r8_sg_flag_00573270 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573270) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004d3018);
        r8_sg_release_00360494(&r8_sg_flag_00573270);
    }
    return slot;
}
