/* GT PSP EBOOT 0x003d70dc - r8 static guard 003d70dc */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_003d70dc(void)
{
    R8SgSlot *slot = &r8_sg_slot_005729f0;
    if (r8_sg_flag_005729e8 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_005729e8) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004c16d8);
        r8_sg_release_00360494(&r8_sg_flag_005729e8);
    }
    return slot;
}
