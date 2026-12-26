/* GT PSP EBOOT 0x0044862c - r8 static guard 0044862c */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_0044862c(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573348;
    if (r8_sg_flag_00573340 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573340) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004d3b20);
        r8_sg_release_00360494(&r8_sg_flag_00573340);
    }
    return slot;
}
