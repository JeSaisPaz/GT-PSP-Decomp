/* GT PSP EBOOT 0x0014C688 - map the two signed bytes at +0x168/+0x169 through 0x14C64C. */
#include "r3_batch.h"

u32 leaf_0014c688_remap_two_bytes(R3Pair168 *self)
{
    u32 i;
    u32 answer = 0u;

    for (i = 0u; i < 2u; ++i) {
        answer = r3_fn_0014c64c((u32)(s32)(s8)self->bytes_168[i]);
        self->bytes_168[i] = (u8)answer;
    }
  return answer;
}
