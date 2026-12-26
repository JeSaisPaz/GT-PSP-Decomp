/* GT PSP EBOOT 0x00439748 - r8 static guard 00439748 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_00439748(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573238;
    if (r8_sg_flag_005731c8 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_005731c8) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004d29e8);
        r8_sg_release_00360494(&r8_sg_flag_005731c8);
    }
    return slot;
}
