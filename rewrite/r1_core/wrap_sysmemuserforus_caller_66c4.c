/* GT PSP EBOOT 0x000166c4 - build a temporary 0x1c object and assign it to the destination slot. */
#include "r1_core.h"

extern void core_factory_00016664(void *slot, u32 argument);
extern void core_assign_00257ad8(void *slot, const void *value);
extern u32 core_release_002579ec(void *slot);

u32 wrap_sysmemuserforus_caller_66c4(void *slot)
{
    GT_PTR32(void) local[4];

    core_factory_00016664(local, 0u);
    if (slot != (void *)local)
        core_assign_00257ad8(slot, GT_LOAD_P(void, local[0]));
    return core_release_002579ec(local);
}
