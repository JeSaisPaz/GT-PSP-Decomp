/* GT PSP EBOOT 0x0044269c - component-wise addition of two four-vectors */
#include "r8_hot_batch_57.h"

void r8_hb57_add_components_0044269c(R8Vec4 *out, const R8Vec4 *a, const R8Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    out->w = a->w + b->w;
}
