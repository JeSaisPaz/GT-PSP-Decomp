/* GT PSP EBOOT 0x0013B010 - unpack the car flags byte +0x780 into four bytes when gear mode is ready. */
#include "r3_batch.h"

u32 leaf_0013b010_read_flags(const R3CarHolder *self, u8 *out)
{
    u32 ret = 0u;

    if (r3_fn_0013aca4(self) != 0u) {
        const R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
        u32 flags = (u8)car->byte_780;

        out[0] = (u8)(flags & 1u);
        out[1] = (u8)((flags >> 1) & 3u);
        out[2] = (u8)((flags >> 3) & 1u);
        out[3] = (u8)((flags >> 4) & 3u);
        ret = 1u;
    }
    return ret;
}
