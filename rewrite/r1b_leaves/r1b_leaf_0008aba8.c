/* GT PSP EBOOT 0x0008aba8 - MReplayInfo frame at index */
#include "r1b_leaves.h"

R1bReplayFrame *mreplayinfo_frame_at(MReplayInfo *self, u32 index)
{
    return &GT_LOAD_P(R1bReplayFrame, GT_LOAD_P(MReplayInfoData, self->data)->frames)[index];
}
