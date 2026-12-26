/* GT PSP EBOOT 0x00438b88 - r8 static guard 00438b88 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_00438b88(void)
{
    R8SgSlot *slot = &r8_sg_slot_005731a0;
    if (r8_sg_flag_00573198 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573198) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004d2660);
        r8_sg_release_00360494(&r8_sg_flag_00573198);
    }
    return slot;
}
