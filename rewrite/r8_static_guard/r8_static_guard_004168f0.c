/* GT PSP EBOOT 0x004168f0 - r8 static guard 004168f0 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_004168f0(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573150;
    if (r8_sg_flag_00573148 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573148) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004cde00);
        r8_sg_release_00360494(&r8_sg_flag_00573148);
    }
    return slot;
}
