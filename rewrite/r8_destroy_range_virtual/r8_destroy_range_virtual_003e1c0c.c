/* GT PSP EBOOT 0x003e1c0c - r8_destroy_range_virtual_003e1c0c */
#include "r8_destroy_range_virtual.h"

void r8_destroy_range_virtual_003e1c0c(R8DrvSlot28 *first, R8DrvSlot28 *last)
{
    for (; first != last; first++) {
        const R8DrvVtbl *vt = GT_LOAD_P(const R8DrvVtbl, first->vtable);
        GT_LOAD_FN(GtFn_R8DrvVtbl_destroy, vt->destroy)(first);
    }
}
