/* GT PSP EBOOT 0x00153C3C - driver-aid target selection and rate-limited ramp. */
#include "r3_rows.h"

void leaf_00153c3c_driver_aid_target(R3CarHolder *self)
{
    const float kOne = gt_fpu_from_bits(0x3F800000u);
    const float kNegOne = gt_fpu_from_bits(0xBF800000u);
    const float kHalf = gt_fpu_from_bits(0x3F000000u);
    const float kNegHalf = gt_fpu_from_bits(0xBF000000u);
    const float kPointOne = gt_fpu_from_bits(0x3DCCCCCDu);
    const float kPointTwo = gt_fpu_from_bits(0x3E4CCCCDu);
    const float kNegPointTwo = gt_fpu_from_bits(0xBE4CCCCDu);
    const float kNineEight = gt_fpu_from_bits(0x411CCCCDu);
    const float kTenKmh = gt_fpu_from_bits(0x4031C71Du);
    const float kGearBlend = gt_fpu_from_bits(0x3F0E38E4u);
    const float kGearLow = gt_fpu_from_bits(0x3E1D89D9u);
    R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
    float target[2];
    u32 mode;
    u32 channels = 1u;
    u32 channel;

    if (spec->kind_140F == 0u)
        return;

    target[0] = r3_rows_data_0048749c;
    target[1] = r3_rows_data_004874a0;
    mode = spec->kind_140F;
    switch (mode) {
    case 1u: {
        u8 on = car->byte_60E;
        if (on == 0u) {
            if (spec->value_1414 <= car->value_6C4) {
                car->byte_60E = 1u;
                on = 1u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            }
        } else if (car->value_6C4 < spec->value_1410) {
            car->byte_60E = 0u;
            on = 0u;
            spec = GT_LOAD_P(R3CarSpec, self->spec);
        }
        target[0] = on == 1u ? kOne : gt_fpu_from_bits(0u);
        break;
    }
    case 2u:
        target[0] = batch_00153ad4_record_progress(car->value_6C4, (R3SpecHolderC *)self);
        break;
    case 4u: {
        u8 on = car->byte_60E;
        u8 side;
        float lateral;
        if (on == 0u) {
            if (spec->value_1414 <= car->value_6C4 && kHalf <= car->field_538) {
                car->byte_60E = 1u;
                on = 1u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            }
        } else if (car->value_6C4 < spec->value_1410 || car->field_538 < kPointOne) {
            car->byte_60E = 0u;
            on = 0u;
            spec = GT_LOAD_P(R3CarSpec, self->spec);
        }
        if (on == 1u)
            target[0] = kOne;
        side = car->byte_60F;
        lateral = gt_fpu_div(car->value_6B8, kNineEight);
        if (side == 0u) {
            if (kHalf <= lateral) {
                side = 1u;
                car->byte_60F = 1u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            } else if (lateral <= kNegHalf) {
                side = 2u;
                car->byte_60F = 2u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            }
        } else if (side == 1u) {
            if (lateral < kPointTwo) {
                side = 0u;
                car->byte_60F = 0u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            }
        } else if (kNegPointTwo < lateral) {
            side = 0u;
            car->byte_60F = 0u;
            spec = GT_LOAD_P(R3CarSpec, self->spec);
        }
        if (side == 1u)
            target[1] = kOne;
        else if (side == 2u)
            target[1] = kNegOne;
        channels = 2u;
        break;
    }
    case 5u: {
        u8 on = car->byte_60E;
        if (on == 0u) {
            if (spec->value_1414 <= car->value_6C4 && kHalf <= car->field_538) {
                car->byte_60E = 1u;
                on = 1u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            }
        } else if (car->value_6C4 < spec->value_1410 || car->field_538 < kPointOne) {
            car->byte_60E = 0u;
            on = 0u;
            spec = GT_LOAD_P(R3CarSpec, self->spec);
        }
        if (on == 1u)
            target[0] = kOne;
        break;
    }
    case 6u: {
        u8 phase = car->byte_60E;
        if (phase == 0u) {
            if (!(car->value_6C4 < kTenKmh) && !(car->field_538 < kHalf)) {
                phase = 2u;
                car->byte_60E = 2u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            } else if (spec->value_1414 <= car->value_6C4) {
                phase = 1u;
                car->byte_60E = 1u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            }
        } else if (phase == 1u) {
            if (!(car->value_6C4 < kTenKmh) && !(car->field_538 < kHalf)) {
                phase = 2u;
                car->byte_60E = 2u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            } else if (car->value_6C4 < spec->value_1410) {
                phase = 0u;
                car->byte_60E = 0u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            }
        } else if (phase == 2u) {
            if (car->field_538 < kPointOne) {
                if (spec->value_1410 <= car->value_6C4) {
                    phase = 1u;
                    car->byte_60E = 1u;
                } else {
                    phase = 0u;
                    car->byte_60E = 0u;
                }
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            } else if (car->value_6C4 < kGearBlend) {
                phase = 0u;
                car->byte_60E = 0u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            }
        }
        if (phase == 2u)
            target[0] = kOne;
        else if (phase == 1u)
            target[0] = kGearLow;
        else
            target[0] = gt_fpu_from_bits(0u);
        break;
    }
    case 8u: {
        u8 phase = car->byte_60E;
        float now = car->value_6C4;
        if (phase == 0u) {
            if (spec->value_1410 <= now) {
                phase = 1u;
                car->byte_60E = 1u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            }
        } else if (phase == 1u) {
            if (now < gt_fpu_sub(spec->value_1410, kTenKmh)) {
                phase = 0u;
                car->byte_60E = 0u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            } else if (spec->value_1414 < now) {
                phase = 2u;
                car->byte_60E = 2u;
                spec = GT_LOAD_P(R3CarSpec, self->spec);
            }
        } else if (now < gt_fpu_sub(spec->value_1414, kTenKmh)) {
            phase = 1u;
            car->byte_60E = 1u;
            spec = GT_LOAD_P(R3CarSpec, self->spec);
        }
        target[0] = phase == 1u ? kOne : gt_fpu_from_bits(0u);
        break;
    }
    default:
        break;
    }

    for (channel = 0u; channel < channels; ++channel) {
        float rate;
        float current;
        float goal;
        if (channel != 0u)
            spec = GT_LOAD_P(R3CarSpec, self->spec);
        rate = spec->rate_1418;
        if (channel == 1u)
            rate = gt_fpu_add(rate, rate);
        current = car->targets_610[channel];
        goal = target[channel];
        if (current < goal) {
            float dt = r3_fn_0015149c(self);
            float next = gt_fpu_add(current, gt_fpu_mul(rate, dt));
            car->targets_610[channel] = next;
            if (goal < next)
                car->targets_610[channel] = goal;
        } else if (goal < current) {
            float dt = r3_fn_0015149c(self);
            float next = gt_fpu_sub(current, gt_fpu_mul(rate, dt));
            car->targets_610[channel] = next;
            if (next < goal)
                car->targets_610[channel] = goal;
        }
    }
}
