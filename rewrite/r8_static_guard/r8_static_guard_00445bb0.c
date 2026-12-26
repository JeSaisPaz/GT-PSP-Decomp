/* GT PSP EBOOT 0x00445bb0 - r8 static guard 00445bb0 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_00445bb0(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573338;
    if (r8_sg_flag_00573330 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573330) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004d39b0);
        r8_sg_release_00360494(&r8_sg_flag_00573330);
    }
    return slot;
}
