/* GT PSP EBOOT 0x004150e4 - r8 static guard 004150e4 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_004150e4(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573110;
    if (r8_sg_flag_00573108 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573108) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004ccd58);
        r8_sg_release_00360494(&r8_sg_flag_00573108);
    }
    return slot;
}
