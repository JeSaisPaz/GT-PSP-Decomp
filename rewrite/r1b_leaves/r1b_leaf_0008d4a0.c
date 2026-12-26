/* GT PSP EBOOT 0x0008d4a0 - ReplayTrack current ghost buffer */
#include "r1b_leaves.h"

u8 *replay_track_ghost_buffer_0008d4a0(R1bReplayTrack *self)
{
    return GT_LOAD_P(u8, self->ghost_buffers[self->cursor_74]);
}
