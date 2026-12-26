/* GT PSP EBOOT 0x00150B78 - update the drive-mode state machine and blend four targets. */
#include "r3_rows.h"

void leaf_00150b78_update_drive_state(R3CarHolder *self)
{
    R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    float pedal = car->field_538;
    float value = car->value_6C4;
    u32 pressed = 0.25f < pedal ? 1u : 0u;
    u32 released = pedal == 0.0f ? 1u : 0u;
    u8 old_state = car->state_778;
    u8 state = old_state;
    u32 i;

    switch (old_state) {
    case 0u:
        if (r3b_data_004ef34c[2].threshold_00 <= value)
            state = 2u;
        break;
    case 2u:
        if (r3b_data_004ef34c[4].threshold_00 <= value)
            state = 4u;
        else if (value < r3b_data_004ef34c[2].field_04)
            state = 0u;
        else if (pressed != 0u)
            state = 3u;
        break;
    case 3u:
        if (value < r3b_data_004ef34c[3].field_04 || released != 0u)
            state = 2u;
        break;
    case 4u:
        if (value < r3b_data_004ef34c[4].field_04)
            state = 2u;
        else if (pressed != 0u)
            state = 5u;
        break;
    case 5u:
        if (value < r3b_data_004ef34c[5].field_04 || released != 0u)
            state = 4u;
        break;
    default:
        break;
    }
    car->state_778 = state;
    if (state != old_state)
        car->byte_779 = 0x0Fu;
    if (car->byte_779 == 0u)
        return;
    {
        float dt = r3_fn_0015149c(self);
        const R3DriveModeRow *row = &r3b_data_004ef34c[state];

        for (i = 0u; i < 4u; ++i) {
            u8 bit = (u8)(1u << i);
            const float *target;
            float *slot;
            float rate;
            float current;

            if ((car->byte_779 & bit) == 0u)
                continue;
            if (i == 0u) {
                target = &row->target_0;
                slot = &car->float_77C;
                rate = r3_rows_data_004ef3f4.rate_0;
            } else if (i == 1u) {
                target = &row->target_1;
                slot = &car->float_780;
                rate = r3_rows_data_004ef3f4.rate_1;
            } else if (i == 2u) {
                target = &row->target_2;
                slot = &car->tail_784[0];
                rate = r3_rows_data_004ef3f4.rate_2;
            } else {
                target = &row->target_3;
                slot = &car->tail_784[1];
                rate = r3_rows_data_004ef3f4.rate_2;
            }
            current = *slot;
            if (current < *target) {
                float step = gt_fpu_mul(rate, dt);
                float next = gt_fpu_add(current, step);

                if (*target <= next) {
                    *slot = *target;
                    car->byte_779 = (u8)(car->byte_779 ^ bit);
                } else {
                    *slot = next;
                }
            } else if (*target < current) {
                float step = gt_fpu_mul(rate, dt);
                float next = gt_fpu_sub(current, step);

                if (next <= *target) {
                    *slot = *target;
                    car->byte_779 = (u8)(car->byte_779 ^ bit);
                } else {
                    *slot = next;
                }
            } else {
                car->byte_779 = (u8)(car->byte_779 ^ bit);
            }
        }
    }
}
