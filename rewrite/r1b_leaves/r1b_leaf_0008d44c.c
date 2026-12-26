/* GT PSP EBOOT 0x0008d44c - ReplayTrack reset limit */
#include "r1b_leaves.h"

u32 replay_track_reset_limit_0008d44c(R1bReplayTrack *self)
{
    self->limit_58 = 0x481907ffu;
    self->flag_6a = 0;
    return 0x481907ffu;
}
