/* GT PSP EBOOT 0x0008d424 - ReplayTrack reset buffer times */
#include "r1b_leaves.h"

u32 replay_track_reset_buffers_0008d424(R1bReplayTrack *self)
{
    self->times_50[0] = 0x481907ffu;
    self->times_50[1] = 0x481907ffu;
    self->flag_6c = 0;
    self->unk_5c = 0;
    self->unk_60 = 0;
    self->flag_68 = 0;
    self->flag_69 = 0;
    return 0x481907ffu;
}
