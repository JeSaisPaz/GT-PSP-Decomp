/* GT PSP EBOOT 0x00355194 - append a tag and four 16-byte source quads as 8-byte packed words */
#include "r7_stream.h"

void stream_render_bytes4_00355194(R7StreamRender *state, s32 tag, const R7StreamSourceQuad *src)
{
    u32 *out;
    u32 *cursor;
    u32 prefix;
    u32 w1;
    u32 w2;
    u32 w3;
    s32 i;

    out = GT_LOAD_P(u32, state->cmd_ptr_5c);
    *out = (u32)tag << 24;
    prefix = ((u32)tag + 1u) << 24;
    cursor = out + 1;
    for (i = 0; i != 4; i++) {
        w1 = src->word[1];
        w2 = src->word[2];
        w3 = src->word[3];
        cursor[0] = prefix | (src->word[0] >> 8);
        cursor[1] = prefix | (w1 >> 8);
        cursor[2] = prefix | (w2 >> 8);
        cursor[3] = prefix | (w3 >> 8);
        cursor += 4;
        src++;
    }
    GT_STORE_P(state->cmd_ptr_5c , cursor);
}
