/* GT PSP EBOOT 0x0003f330 - build a temporary 0xf0 core object and assign it to the destination slot. */
#include "r1_core.h"

extern void core_build_0003f2e0(void *slot);
extern void core_assign_00257ad8(void *slot, const void *value);
extern u32 core_release_002579ec(void *slot);

u32 wrap_sysmemuserforus_caller_f330(void *slot)
{
    GT_PTR32(void) local[4];

    core_build_0003f2e0(local);
    if (slot != (void *)local)
        core_assign_00257ad8(slot, GT_LOAD_P(void, local[0]));
    return core_release_002579ec(local);
}
