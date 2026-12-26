/* GT PSP EBOOT 0x000054dc - DOM-load the car array (build flag 1, row callback 0x00004640) into a temp slot, then assign it to the destination. */
#include "r1_io.h"

u32 adhoc_init_0049D4_loadCarArray(void *self, u32 a1, u32 a2)
{
    GT_PTR32(void) local[4];

    io_dom_node_build_00004f2c(local, a1, a2, 1u, io_dom_row_callback_00004640);
    if (self != (void *)local)
        io_slot_assign_00257ad8(self, GT_LOAD_P(void, local[0]));
    return io_slot_release_002579ec(local);
}
