/* GT PSP EBOOT 0x00017660 - deserialise a collection header and record array. */
#include "gtgarage.h"

void *car_collection_serialize_into(GtCarCollectionData *c, const void *in)
{
    const u8 *buf;
    s32 count;

    buf = (const u8 *)in;
    count = (s32)((u32)buf[0] | ((u32)buf[1] << 8) | ((u32)buf[2] << 16) | ((u32)buf[3] << 24));
    car_collection_destroy_records(c);
    car_collection_init(c, count);
    __builtin_memcpy(c, buf, 0x30);
    gt_guest_memcpy(GT_LOAD_P(CarCollectionRecord, c->records), buf + 0x30, (u32)count * 0x22u);
    return (void *)(buf + 0x30 + (u32)count * 0x22u);
}
