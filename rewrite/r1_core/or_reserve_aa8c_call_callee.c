/* GT PSP EBOOT 0x00007ec4 - initialise a two-word slot with vtable 0x004b8d10 and a value. */
#include "r1_core.h"

const u8 *or_reserve_aa8c_call_callee(GtCoreSlotObject *slot, u32 value)
{
    slot->value = value;
    GT_STORE_P(slot->vtbl , core_vtable_004b8d10);
    return GT_LOAD_P(const u8, slot->vtbl);
}
