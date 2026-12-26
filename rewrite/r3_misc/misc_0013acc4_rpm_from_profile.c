/* GT PSP EBOOT 0x0013ACC4 - convert input rpm and evaluate the profile table at setup+0x270. */
#include "r3_misc.h"

float misc_0013acc4_rpm_from_profile(float x, R3MiscStateSetup *self)
{
    const float two_pi = r3m_bitsf(0x40C90FDBu);
    float rpm = r3m_mul(x, 60.0f);
    u32 kind;
    rpm = gt_fpu_div(rpm, two_pi);
    if (rpm < 0.0f)
        rpm = gt_fpu_neg(rpm);
    kind = GT_LOAD_P(R3CarSpec, self->setup)->gear_profile.kind_12;
    if (kind == 3u) {
        if (rpm < 1200.0f)
            return r3m_bitsf(0x43C7EB85u);
        if (rpm < 1500.0f)
            return gt_fpu_div(r3m_bitsf(0x48E90B77u), rpm);
        if (rpm < 5900.0f)
            return gt_fpu_div(
                gt_fpu_mul(
                    gt_fpu_mul(
                        gt_fpu_add(
                            gt_fpu_mul(gt_fpu_sub(rpm, 1500.0f),
                                       r3m_bitsf(0xBACA90D8u)),
                            68.0f),
                        r3m_bitsf(0x44330CCDu)),
                    r3m_bitsf(0x411CCCCDu)),
                rpm);
        if (rpm < 6500.0f)
            return gt_fpu_mul(gt_fpu_div(gt_fpu_sub(6500.0f, rpm), 600.0f),
                              r3m_bitsf(0x42919C0Au));
        return 0.0f;
    }
    if (rpm < 400.0f)
        return r3m_bitsf(0x43AEEE15u);
    if (rpm < 1040.0f)
        return gt_fpu_add(
            gt_fpu_mul(gt_fpu_sub(rpm, 400.0f), r3m_bitsf(0xBD93B4A5u)),
            r3m_bitsf(0x43AEEE15u));
    if (rpm < 5600.0f)
        return gt_fpu_div(r3m_bitsf(0x489A3887u), rpm);
    if (rpm < 6000.0f)
        return gt_fpu_mul(gt_fpu_div(gt_fpu_sub(6000.0f, rpm), 400.0f),
                          r3m_bitsf(0x42619A5Fu));
    return 0.0f;
}
