/* GT PSP EBOOT 0x00200fec - probe a holder and release it when the check succeeds. */
#include "r4_ui.h"

void *r4_tgt_00200bdc(void *self, void *slot, void *a2, void *a3);
u32 r4_tgt_00272f20(void *obj, void *found, void *a2, void *a3);
u32 r4_tgt_00257ad8(void *self, void *value, void *a2, void *a3);

u32 r4_probe_then_release_00200fec(void *self, void *slot, void *a2, void *a3)
{
    const R4UiPtr0 *holder = slot;
    void *obj = GT_LOAD_P(void, holder->f_00);
    if (obj != 0) {
        void *found = r4_tgt_00200bdc(self, slot, a2, a3);
        if (r4_tgt_00272f20(obj, found, a2, a3) != 0u) {
            (void)r4_tgt_00257ad8(self, GT_LOAD_P(void, holder->f_00), a2, a3);
            return 1u;
        }
    }
    return 0u;
}
