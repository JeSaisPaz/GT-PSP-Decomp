/* GT PSP EBOOT 0x0014D5C4 - select the drive-assist output mode from the setup record. */
#include "r3_rows.h"

u32 leaf_0014d5c4_configure_mode(R3CarSetup *self, u8 *kind, u8 *flag, u8 *driven, u8 *mode,
                                float *factor, float *weight)
{
    const float kScale = r3_bits_f32(0x3C23D70Au);
    const float kAngleRate = r3_bits_f32(0x3EB851EBu);
    const float kGravity = r3_bits_f32(0x411CCCCDu);
    const float kHundred = r3_bits_f32(0x42C80000u);
    const float kDegree = r3_bits_f32(0x3C8EFA35u);
    const float kOne = r3_bits_f32(0x3F800000u);
    u8 source_byte;
    u8 share_byte;
    float share;
    float mass;
    u32 selected;

    *kind = 1;
    *flag = 0;
    *driven = 0;
    *mode = 0;
    *factor = 0.0f;
    *weight = 0.0f;
    switch (self->byte_128) {
    case 0:
    case 3:
    case 4:
        *kind = 0;
        *driven = 1;
        break;
    case 1:
        *kind = 1;
        *driven = 0;
        break;
    case 2:
        *factor = gt_fpu_mul((float)self->byte_12A, kScale);
        *driven = 1;
        switch (self->byte_129) {
        case 0:
            *kind = 2;
            *driven = 0;
            *mode = 2;
            break;
        case 2:
            *kind = 4;
            *mode = 1;
            if (!(self->byte_12A < 0x32u))
                *factor = kOne;
            source_byte = self->byte_12B;
            selected = source_byte != 0u ? (u32)source_byte : 8u;
            *weight = gt_fpu_mul((float)(selected * 10u), kGravity);
            break;
        case 3:
            *kind = 5;
            *mode = 2;
            *factor = gt_fpu_mul(*factor, kAngleRate);
            {
                u8 is_six = self->byte_158 == 6u ? 1u : 0u;

                *flag = is_six;
                source_byte = r3_rows_data_004da0e0[is_six];
                share_byte = r3_rows_data_004da0e4[is_six];
                share = gt_fpu_div((float)share_byte, kHundred);
                mass = gt_fpu_mul((float)((u32)source_byte * 10u), kGravity);
                *factor = gt_fpu_mul(share, *factor);
                *weight = mass;
            }
            break;
        case 4:
            *kind = 6;
            *mode = 1;
            if (*factor != 0.0f) {
                float product = gt_fpu_mul(*factor, kHundred);

                product = gt_fpu_mul(product, kDegree);
                *factor = gt_fpu_div(kOne, product);
            }
            source_byte = self->byte_12B;
            selected = source_byte != 0u ? (u32)source_byte : 15u;
            *weight = gt_fpu_mul((float)(selected * 10u), kGravity);
            break;
        case 5:
            *kind = 7;
            *mode = 2;
            r3_fn_001435f0();
            return (u8) (*kind);
        case 6:
            *kind = 9;
            *driven = 0;
            *mode = 1;
            break;
        case 7:
            *kind = 8;
            *mode = 2;
            break;
        case 8:
            *kind = 10;
            *mode = 2;
            *weight = gt_fpu_mul((float)self->byte_12B, kGravity);
            break;
        case 9:
            *kind = 11;
            *driven = 0;
            *mode = 1;
            source_byte = self->byte_12B;
            selected = source_byte != 0u ? (u32)source_byte : 15u;
            *weight = gt_fpu_mul((float)(selected * 10u), kGravity);
            break;
        default:
            *kind = 3;
            *mode = 2;
            break;
        }
        break;
    default:
        break;
    }
    return (u8) (*kind);
}
