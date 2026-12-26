/* GT PSP EBOOT 0x00016c68 - add a car to the recently-rode list. */
#include "gtgarage.h"

void car_collection_add_recent(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                               u32 colour)
{
    (void)unused;
    volatile u32 r = car_collection_list_add(c, c->recent, code_low, code_high, (u8)colour);
    (void)r;
}
