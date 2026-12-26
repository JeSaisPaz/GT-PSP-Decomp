/* GT PSP EBOOT 0x004152b0 - r8 static guard 004152b0 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_004152b0(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573130;
    if (r8_sg_flag_00573128 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573128) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004ccdb8);
        r8_sg_release_00360494(&r8_sg_flag_00573128);
    }
    return slot;
}
