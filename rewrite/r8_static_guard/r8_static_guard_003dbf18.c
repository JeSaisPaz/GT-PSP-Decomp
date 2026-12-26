/* GT PSP EBOOT 0x003dbf18 - r8 static guard 003dbf18 */
#include "r8_static_guard.h"

R8SgSlot *r8_static_guard_003dbf18(void)
{
    R8SgSlot *slot = &r8_sg_slot_00572a20;
    if (r8_sg_flag_00572a18 == 0u && r8_sg_acquire_0036041c(&r8_sg_flag_00572a18) != 0) {
        GT_STORE_P(slot->ctor , r8_sg_ctor_004c2768);
        r8_sg_release_00360494(&r8_sg_flag_00572a18);
    }
    return slot;
}
