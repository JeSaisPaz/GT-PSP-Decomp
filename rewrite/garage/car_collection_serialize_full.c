/* GT PSP EBOOT 0x000170d8 - serialise the whole collection into a flat buffer. */
#include "gtgarage.h"

void *car_collection_serialize_full(GtCarCollectionData *c, void *out)
{
    u8 *buf;
    u8 *p;
    u32 i;

    buf = (u8 *)out;
    for (i = 0; i < 0x30; ++i)
        buf[i] = ((u8 *)c)[i];
    gt_guest_memcpy(buf + 0x30, GT_LOAD_P(CarCollectionRecord, c->records), (u32)c->record_count * 0x22u);
    p = buf + 0x30 + (u32)c->record_count * 0x22u;
    for (i = 0; i < 0x190; ++i)
        p[i] = ((u8 *)c->recent)[i];
    p += 0x190;
    for (i = 0; i < 0x190; ++i)
        p[i] = ((u8 *)c->newly_gained)[i];
    p += 0x190;
    for (i = 0; i < 30; ++i)
        p = (u8 *)car_collection_serialize_favorite(&c->favorites[i], p);
    return p;
}
