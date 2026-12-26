/* GT PSP EBOOT 0x00145AF4 - forward the holder's entry pointer and byte to the +0x2000 record wrapper. */
#include "r3_leaves.h"

u8 *leaf_00145af4_entry_plus_2000(const R3CallArgs *args)
{
    return r3_fn_00149018(GT_LOAD_P(R3LeafArray4, args->self_00), (u32)*GT_LOAD_P(const u8, args->second_08));
}
