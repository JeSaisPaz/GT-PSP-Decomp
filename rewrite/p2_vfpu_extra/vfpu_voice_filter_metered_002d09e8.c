/* GT PSP EBOOT 0x002d09e8 - voice handler 3: filter the samples in place and meter the result */
#include "p2_vfpu_extra.h"

void vfpu_voice_filter_metered_002d09e8(GtVfpuVoiceMeter *self, s16 *pcm, s32 frames)
{
    float peak[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float energy[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    s32 pairs = frames >> 1;
    s32 lane;

    self->frames_30 += frames;
    if (pairs < 2)
        pairs = 2;   /* the pipelined EBOOT loop always runs its two-pair epilogue */
    for (; pairs != 0; --pairs, pcm += 4) {
        float out[4];

        gt_vfpu_extra_filter_pair(self, pcm, out);
        gt_vfpu_extra_measure(out, peak, energy);
        for (lane = 0; lane < 4; ++lane)
            pcm[lane] = gt_vfpu_extra_to_s16(out[lane]);
    }
    gt_vfpu_extra_accumulate(self, peak, energy);
    if (self->frames_30 >= GT_VFPU_METER_PERIOD)
        vfpu_voice_report_levels_002d07e4(self);
}
