/* GT PSP EBOOT 0x00439c4c - r8 static guard 00439c4c */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_00439c4c(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573268;
    if (r8_sg_flag_00573260 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573260) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004d2cf0);
        r8_sg_release_00360494(&r8_sg_flag_00573260);
    }
    return slot;
}
