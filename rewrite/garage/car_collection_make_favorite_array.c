/* GT PSP EBOOT 0x00019d34 - build the HArray of favourite cars. */
#include "gtgarage.h"

GtHValue *car_collection_make_favorite_array(GtHValue *out, GtCarCollectionData *c, u32 flag_word)
{
    u8 flag = (u8) flag_word;
    u32 i;
    GtCarParameterHandle *h;
    GtHValue elem;
    GtHValue wrapped;
    u64 code;
    u64 code2;
    u64 code3;
    u32 colour;
    u32 colour2;
    u32 count;

    gt_harray_new(out);
    for (i = 0; i < 30; ++i) {
        h = &c->favorites[i];
        code = car_parameter_code(h);
        if ((u32)code == 0xffffffffu && (u32)(code >> 32) == 0xffffffffu)
            return out;
        if (flag == 0) {
            car_parameter_wrap_handle(&wrapped, h, 0);
            GT_ARRAY_APPEND(GT_LOAD_P(GtHObject, out->object), wrapped);
            gt_hvalue_release(&wrapped);
        } else {
            code = car_parameter_code(h);
            colour = (u32)car_parameter_colour(h);
            count = car_collection_record_count_at_code64(c, 0, (u32) code, (u32) (code >> 32), colour);
            code2 = car_parameter_code(h);
            colour2 = (u32)car_parameter_colour(h);
            code3 = code2;
            (void)code3;
            (void)colour2;
            gt_harray_insert_code64(&elem, 0, (u32) code2, (u32) (code2 >> 32), colour2, count);
            GT_ARRAY_APPEND(GT_LOAD_P(GtHObject, out->object), elem);
            gt_hvalue_release(&elem);
        }
    }
    return out;
}
