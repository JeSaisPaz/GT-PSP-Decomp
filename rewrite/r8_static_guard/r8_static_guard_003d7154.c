/* GT PSP EBOOT 0x003d7154 - r8 static guard 003d7154 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_003d7154(void)
{
    R8SgSlot *slot = &r8_sg_slot_005729f4;
    if (r8_sg_flag_005729e0 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_005729e0) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004c1708);
        r8_sg_release_00360494(&r8_sg_flag_005729e0);
    }
    return slot;
}
