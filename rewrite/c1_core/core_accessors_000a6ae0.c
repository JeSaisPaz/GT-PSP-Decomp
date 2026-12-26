/* GT PSP EBOOT 0x000a6ae0 - member forward +0x0 */
#include "c1_core.h"

extern u32 ext_000a6774(float, float, float, float, void *, void *);

u32 core_accessors_000a6ae0(GtCoreU32_0 *self, void *object, float a, float b, float c, float d)
{
    return ext_000a6774(a, b, c, d, gt_ptr_from_u32(self->value), object);
}
