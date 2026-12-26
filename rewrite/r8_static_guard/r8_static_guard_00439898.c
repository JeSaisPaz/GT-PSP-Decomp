/* GT PSP EBOOT 0x00439898 - r8 static guard 00439898 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_00439898(void)
{
    R8SgSlot *slot = &r8_sg_slot_00573248;
    if (r8_sg_flag_00573240 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00573240) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004d2a70);
        r8_sg_release_00360494(&r8_sg_flag_00573240);
    }
    return slot;
}
