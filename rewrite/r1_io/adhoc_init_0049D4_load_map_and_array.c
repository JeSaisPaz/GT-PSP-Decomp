/* GT PSP EBOOT 0x00005608 - DOM-load a map and array (build flag 0, no row callback) into a temp slot, then assign it to the destination. */
#include "r1_io.h"

u32 adhoc_init_0049D4_load_map_and_array(void *self, u32 a1, u32 a2)
{
    GT_PTR32(void) local[4];

    io_dom_node_build_00004f2c(local, a1, a2, 0u, 0);
    if (self != (void *)local)
        io_slot_assign_00257ad8(self, GT_LOAD_P(void, local[0]));
    return io_slot_release_002579ec(local);
}
