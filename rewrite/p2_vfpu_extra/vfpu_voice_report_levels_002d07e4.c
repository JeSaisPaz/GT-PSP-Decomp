/* GT PSP EBOOT 0x002d07e4 - voice level meter: publish peak, clip and RMS levels and start a new period */
#include "p2_vfpu_extra.h"

void vfpu_voice_report_levels_002d07e4(GtVfpuVoiceMeter *self)
{
    float per_frame = gt_fpu_div(1.0f, gt_fpu_cvt_s_w(self->frames_30));
    s32 side;

    for (side = 0; side < 2; ++side) {
        float peak = self->peak_10[side];

        if (peak < self->peak_10[side + 2])
            peak = self->peak_10[side + 2];
        self->peak_88[side] = peak;
        self->clipped_98[side] = 0.99993896f < peak;
        self->rms_90[side] = gt_fpu_sqrt(gt_fpu_mul(per_frame, gt_fpu_add(self->energy_20[side], self->energy_20[side + 2])));
    }
    __builtin_memset(self->peak_10, 0, sizeof(self->peak_10));
    __builtin_memset(self->energy_20, 0, sizeof(self->energy_20));
    self->frames_30 = 0;
}
