/* GT PSP EBOOT 0x003e1c58 - r8_destroy_range_virtual_003e1c58 */
#include "r8_destroy_range_virtual.h"

void r8_destroy_range_virtual_003e1c58(R8DrvSlot60 *first, R8DrvSlot60 *last)
{
    for (; first != last; first++) {
        const R8DrvVtbl *vt = GT_LOAD_P(const R8DrvVtbl, first->vtable);
        GT_LOAD_FN(GtFn_R8DrvVtbl_destroy, vt->destroy)(first);
    }
}
