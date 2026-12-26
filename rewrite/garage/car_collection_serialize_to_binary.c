/* GT PSP EBOOT 0x00018240 - serialise a collection into a binary HValue. */
#include "gtgarage.h"

extern char PTR_FUN_004ba450[];

void *car_collection_serialize_to_binary(GtHValue *out, void *obj)
{
    GtCarCollectionData *c;
    GtHValue buf;
    s32 size;

    c = car_collection_engine_of_script((GtScriptObject *)obj);
    size = car_collection_copy_size(c);
    FUN_002910d0(&buf, 0, (u32)size, 16);
    car_collection_serialize_full(c, GT_LOAD_P(void, ((GtHValueBinary *)GT_LOAD_P(GtHObject, buf.object))->data));
    gt_harray_copy_elem(out, &buf);
    gt_hvalue_release(&buf);
    return out;
}
