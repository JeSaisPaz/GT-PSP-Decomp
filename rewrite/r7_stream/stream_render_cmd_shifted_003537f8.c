/* GT PSP EBOOT 0x003537f8 - append a shifted float-bits payload command word */
#include "r7_stream.h"

void stream_render_cmd_shifted_003537f8(float payload_bits, R7StreamRender *state, s32 offset_a, s32 offset_b)
{
    u32 *cmd;
    u32 bits;

    __builtin_memcpy(&bits, &payload_bits, 4);
    cmd = GT_LOAD_P(u32, state->cmd_ptr_5c);
    cmd[0] = (((u32)offset_b + (u32)offset_a) * 0x1000000u) | (bits >> 8);
    GT_STORE_P(state->cmd_ptr_5c , cmd + 1);
}
