/* GT PSP EBOOT 0x0009322c - CarDriverParameter::set_ai_skill */
#include "gtparams.h"

u8 *CarDriverParameter__set_ai_skill(CarDriverParameter *self, u32 first, u32 second)
{
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);
    s32 a = (s32)first;
    s32 b = (s32)second;
    u8 clamped_a;
    u8 clamped_b;

    if (a < 10)
        clamped_a = 10u;
    else if (a < 201)
        clamped_a = (u8)(first & 0xFFu);
    else
        clamped_a = 200u;
    if (b < 10)
        clamped_b = 10u;
    else if (b < 201)
        clamped_b = (u8)(second & 0xFFu);
    else
        clamped_b = 200u;
    data->ai_first = clamped_a;
    data->ai_second = clamped_b;
    data->unk_0a9[0] = 0;
    data->unk_0a9[1] = 0;
    data->unk_0ac = 0;
    data->ai_grove_level = 0;
    data->unk_0ae = 0;
    data->ai_level = 0;
    return &data->ai_second;
}
