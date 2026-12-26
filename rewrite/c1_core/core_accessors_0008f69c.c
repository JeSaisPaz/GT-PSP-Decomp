/* GT PSP EBOOT 0x0008f69c - member forward +0x0 */
#include "c1_core.h"

extern void ext_0008f47c(float, float, void *);

void core_accessors_0008f69c(GtCoreU32_0 *self, float a, float b)
{
    ext_0008f47c(a, b, gt_ptr_from_u32(self->value));
    return;
}
