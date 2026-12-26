/* GT PSP EBOOT 0x002d0df4 - voice handler 1: meter the samples, leaving them unchanged */
#include "p2_vfpu_extra.h"

void vfpu_voice_meter_002d0df4(GtVfpuVoiceMeter *self, const s16 *pcm, s32 frames)
{
    float peak[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float energy[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    s32 pairs = frames >> 1;
    s32 lane;

    self->frames_30 += frames;
    if (pairs < 1)
        pairs = 1;
    for (; pairs != 0; --pairs, pcm += 4) {
        float x[4];

        for (lane = 0; lane < 4; ++lane)
            x[lane] = gt_vfpu_extra_from_s16(pcm[lane]);
        gt_vfpu_extra_measure(x, peak, energy);
    }
    gt_vfpu_extra_accumulate(self, peak, energy);
    if (self->frames_30 >= GT_VFPU_METER_PERIOD) {
        __builtin_memset(self->carry_00, 0, sizeof(self->carry_00));
        vfpu_voice_report_levels_002d07e4(self);
    }
}
