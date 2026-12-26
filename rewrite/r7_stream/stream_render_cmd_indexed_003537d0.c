/* GT PSP EBOOT 0x003537d0 - append an indexed mode command word */
#include "r7_stream.h"

void stream_render_cmd_indexed_003537d0(R7StreamRender *state, s32 base_index, s32 mode, u32 payload)
{
    u32 *cmd;
    u32 tag;

    cmd = GT_LOAD_P(u32, state->cmd_ptr_5c);
    tag = ((u32)base_index + (u32)mode * 3u) * 0x1000000u;
    cmd[0] = tag | (payload & 0xffffffu);
    GT_STORE_P(state->cmd_ptr_5c , cmd + 1);
}
