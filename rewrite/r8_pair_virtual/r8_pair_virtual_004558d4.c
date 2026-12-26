/* GT PSP EBOOT 0x004558d4 - r8 pair virtual 004558d4 */
#include "r8_pair_virtual.h"

u64 r8_pair_virtual_004558d4(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1,
       u32 unused2, u32 unused3)
{
    R8PvPair a_copy = *a;
    R8PvPair b_copy = *b;
    R8PvSlotFn target = GT_LOAD_FN(GtFn_R8PvVtbl_slot6, GT_LOAD_P(const R8PvVtbl, self->vtbl)->slot6);
    (void)unused2;
    (void)unused3;
    return target(self, &a_copy, &b_copy, a3, t0, t1, a_copy.first, GT_LOAD_P(const R8PvVtbl, self->vtbl));
}
