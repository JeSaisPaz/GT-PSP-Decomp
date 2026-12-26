/* GT PSP EBOOT 0x0001740c - deserialise the whole collection from a flat buffer. */
#include "gtgarage.h"

void car_collection_unserialize_full(GtCarCollectionData *c, const void *in)
{
    const u8 *buf;
    const u8 *p;
    s32 i;

    car_collection_destroy_records(c);
    buf = (const u8 *)in;
    {
        u32 count;
        count = (u32)buf[0] | ((u32)buf[1] << 8) | ((u32)buf[2] << 16) | ((u32)buf[3] << 24);
        car_collection_init(c, (s32)count);
    }
    __builtin_memcpy(c, buf, 0x30);
    gt_guest_memcpy(GT_LOAD_P(CarCollectionRecord, c->records), buf + 0x30, (u32)c->record_count * 0x22u);
    p = buf + 0x30 + (u32)c->record_count * 0x22u;
    __builtin_memcpy(c->recent, p, 0x190);
    __builtin_memcpy(c->newly_gained, p + 0x190, 0x190);
    p += 0x320;
    for (i = 0; i < 30; ++i)
        p = (const u8 *)car_collection_unserialize_favorite(&c->favorites[i], p);
}
