/* GT PSP EBOOT 0x001725c0 - if the object's name equals "vector", parse up to two floats */
#include "p2r9_misc.h"

void p2r9_misc_001725c0(GtMiscVectorOwner *self, u32 stream)
{
    GtMiscParseFrame frame;
    u8 *text_data;
    u8 *literal_data;
    u32 text_length;
    u32 literal_length;
    u32 compare_length;
    s32 cmp;
    s32 status;
    float *cursor;
    float *end;
    s32 item;

    FUN_00384f44(&frame.text_data, self->string_obj);
    FUN_00381eb8(&frame.literal_data, gen_str_0049ee50, &frame.string_tag);

    text_data = GT_LOAD_P(u8, frame.text_data);
    literal_data = GT_LOAD_P(u8, frame.literal_data);
    text_length = p2r9_misc_string_length(text_data);
    literal_length = p2r9_misc_string_length(literal_data);
    frame.text_length = text_length;
    frame.literal_length = literal_length;

    compare_length = text_length <= literal_length ? text_length : literal_length;
    cmp = FUN_00332170(text_data, literal_data, (s32)compare_length);
    status = (s32)(text_length - literal_length);
    if (cmp != 0)
        status = cmp;

    p2r9_misc_release_string(literal_data, &frame.literal_tag);
    p2r9_misc_release_string(text_data, &frame.text_tag);
    if (status != 0)
        return;

    GT_STORE_P(frame.cell , gen_arru8_00570fdc);
    (void)FUN_00183a74(stream, &frame.cell);
    frame.values[0] = gt_fpu_from_bits(gen_data_00487d9c);
    frame.values[1] = gt_fpu_from_bits(gen_data_00487da0);

    cursor = frame.values;
    end = frame.values + 2;
    for (;;) {
        item = FUN_00183a74(stream, &frame.cell);
        if (item == -1) {
            FUN_0018282c(stream, 1);
            break;
        }
        if (item == 0x7d)
            break;
        {
            u64 bits = FUN_00373bf4(GT_LOAD_P(u8, frame.cell));
            *cursor = FUN_0036dec8((u32)bits, (u32)(bits >> 32));
        }
        ++cursor;
        if (cursor == end) {
            FUN_0018282c(stream, 1);
            break;
        }
    }

    {
        u32 i;
        for (i = 0u; i < 2u; ++i) {
            float *out = GT_LOAD_P(float, self->values);
            out[i] = frame.values[i];
        }
    }

    p2r9_misc_release_string(GT_LOAD_P(u8, frame.cell), &frame.cell_tag);
}
