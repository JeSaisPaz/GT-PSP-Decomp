/* GT PSP EBOOT 0x00439510 - r8 static guard 00439510 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_00439510(void)
{
    R8SgSlot *slot = &r8_sg_slot_005731b0;
    if (r8_sg_flag_005731a8 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_005731a8) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004d2940);
        r8_sg_release_00360494(&r8_sg_flag_005731a8);
    }
    return slot;
}
