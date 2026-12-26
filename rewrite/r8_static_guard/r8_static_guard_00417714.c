/* GT PSP EBOOT 0x00417714 - r8 static guard 00417714 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_00417714(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573178;
    if (r8_sg_flag_00573170 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573170) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004cde80);
        r8_sg_release_00360494(&r8_sg_flag_00573170);
    }
    return slot;
}
