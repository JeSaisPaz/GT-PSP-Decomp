/* GT PSP EBOOT 0x003a63a8 - store value into *slot, return whether it changed. */
#include "r7_light.h"

u32 light_store_changed_003a63a8(s32 *slot, s32 value)
{
    s32 old_value;

    old_value = *slot;
    *slot = value;
    return (u8) (old_value != value);
}
