/* GT PSP EBOOT 0x00149934 - class code from the record body byte +0x270. */
#include "r3_batch.h"

u32 leaf_00149934_slot_class(const R3LeafArray4 *self, u32 index)
{
    const R3RecordBody *body = (const R3RecordBody *)r3_fn_00148f58(self, index);
    u32 state = body->byte_270;

    if (state >= 12u)
        return 2u;
    if (state < 2u)
        return state;
    if (state < 4u)
        return 5u - state;
    if (state < 8u)
        return 4u;
    return (state == 9u || state == 11u) ? 3u : 2u;
}
