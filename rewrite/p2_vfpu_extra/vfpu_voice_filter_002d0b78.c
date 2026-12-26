/* GT PSP EBOOT 0x002d0b78 - voice handler 2: filter the samples in place */
#include "p2_vfpu_extra.h"

void vfpu_voice_filter_002d0b78(GtVfpuVoiceMeter *self, s16 *pcm, s32 frames)
{
    s32 pairs = (frames >> 2) * 2;
    s32 lane;

    self->frames_30 += frames;
    if (pairs < 10)
        pairs = 10;   /* the pipelined EBOOT loop always runs its five-block epilogue */
    for (; pairs != 0; --pairs, pcm += 4) {
        float out[4];

        gt_vfpu_extra_filter_pair(self, pcm, out);
        for (lane = 0; lane < 4; ++lane)
            pcm[lane] = gt_vfpu_extra_to_s16(out[lane]);
    }
    if (self->frames_30 >= GT_VFPU_METER_PERIOD)
        vfpu_voice_report_levels_002d07e4(self);
}
