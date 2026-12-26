/* GT PSP EBOOT 0x001d35d8 - build a temporary stream, bind a member and register it. */
#include "r4_ui.h"

void r4_tgt_0031c920(void *slot, const void *table, void *a2, void *a3);
u32 r4_tgt_0031c968(void *slot, u32 value, void *a2, void *a3);
void r4_tgt_00381eb8(void *self, u32 value, void *slot, void *a3);

void *r4_build_and_bind_001d35d8(void *self, void *source, void *a2, void *a3)
{
    const R4UiSource8 *src = source;
    u32 temp[2] = { 0u }, extra = 0u;
    (void)r4_tgt_0031c920(temp, r4_data_00488fd8, a2, a3);
    u32 mid = r4_tgt_0031c968(temp, src->f_08, a2, a3);
    (void)r4_tgt_00381eb8(self, mid, &extra, a3);
    return self;
}
