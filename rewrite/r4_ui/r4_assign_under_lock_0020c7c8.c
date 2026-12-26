/* GT PSP EBOOT 0x0020c7c8 - assign a holder field under the object lock. */
#include "r4_ui.h"

void r4_tgt_003304e0(const void *lock, void *source, void *a2, void *a3);
u32 r4_tgt_00257ad8(void *target, void *value, void *a2, void *a3);
u32 r4_tgt_0033057c(const void *lock, void *source, void *a2, void *a3);

u32 r4_assign_under_lock_0020c7c8(void *self, void *source, void *a2, void *a3)
{
    const R4UiPtr0 *holder = source;
    void *target = (u8 *)self + 0x00000070u;
    (void)r4_tgt_003304e0(r4_data_004f21b0, source, a2, a3);
    if (target != source)
        (void)r4_tgt_00257ad8(target, GT_LOAD_P(void, holder->f_00), a2, a3);
    return r4_tgt_0033057c(r4_data_004f21b0, source, a2, a3);
}
