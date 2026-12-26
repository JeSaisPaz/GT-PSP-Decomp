/* GT PSP EBOOT 0x004399e8 - r8 static guard 004399e8 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_004399e8(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573258;
    if (r8_sg_flag_00573250 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573250) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004d2af8);
        r8_sg_release_00360494(&r8_sg_flag_00573250);
    }
    return slot;
}
