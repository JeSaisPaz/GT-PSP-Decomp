/* GT PSP EBOOT 0x00353714 - append the two-word command for a display-list word */
#include "r7_stream.h"

void stream_render_cmd_00353714(R7StreamRender *state, u32 value)
{
    u32 *cmd;

    cmd = GT_LOAD_P(u32, state->cmd_ptr_5c);
    state->word_244 = value;
    cmd[0] = (value & 0xffffffu) | 0x5c000000u;
    cmd[1] = (value >> 24) | 0x5d000000u;
    GT_STORE_P(state->cmd_ptr_5c , cmd + 2);
}
