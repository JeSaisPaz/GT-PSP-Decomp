/* GT PSP EBOOT 0x004151b4 - r8 static guard 004151b4 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_004151b4(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573120;
    if (r8_sg_flag_00573118 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573118) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004ccd88);
        r8_sg_release_00360494(&r8_sg_flag_00573118);
    }
    return slot;
}
