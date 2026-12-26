/* GT PSP EBOOT 0x00017324 - serialise the collection header and record array. */
#include "gtgarage.h"

void *car_collection_serialize(GtCarCollectionData *c, void *out)
{
    u32 i;
    u32 *dst;
    u32 *src;
    u8 *p;

    dst = (u32 *)out;
    src = (u32 *)c;
    for (i = 0; i < 12; ++i)
        dst[i] = src[i];
    gt_guest_memcpy((u8 *)out + 0x30, GT_LOAD_P(CarCollectionRecord, c->records), (u32)c->record_count * 0x22u);
    p = (u8 *)out + 0x30 + (u32)c->record_count * 0x22u;
    return p;
}
