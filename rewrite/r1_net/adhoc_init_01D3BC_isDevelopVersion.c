/* GT PSP EBOOT 0x0001d514 - build a temporary object and assign it to the destination slot. */
#include "r1_net.h"

extern void net_build_00281b1c(void *slot, u32 argument);
extern void net_assign_00257ad8(void *slot, const void *value);
extern u32 net_release_002579ec(void *slot);

u32 adhoc_init_01D3BC_isDevelopVersion(void *slot)
{
    GT_PTR32(void) local[4];

    net_build_00281b1c(local, 0u);
    if (slot != (void *)local)
        net_assign_00257ad8(slot, GT_LOAD_P(void, local[0]));
    return net_release_002579ec(local);
}
