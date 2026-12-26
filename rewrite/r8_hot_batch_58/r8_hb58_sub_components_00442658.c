/* GT PSP EBOOT 0x00442658 - component-wise subtract of two four-vectors */
#include "r8_hot_batch_58.h"

void r8_hb58_sub_components_00442658(R8Vec4 *out, const R8Vec4 *a, const R8Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = a->w - b->w;
}
