/* GT PSP EBOOT 0x003e1b74 - r8_destroy_range_virtual_003e1b74 */
#include "r8_destroy_range_virtual.h"

void r8_destroy_range_virtual_003e1b74(R8DrvSlot40 *first, R8DrvSlot40 *last)
{
    for (; first != last; first++) {
        const R8DrvVtbl *vt = GT_LOAD_P(const R8DrvVtbl, first->vtable);
        GT_LOAD_FN(GtFn_R8DrvVtbl_destroy, vt->destroy)(first);
    }
}
