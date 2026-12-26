/* GT PSP EBOOT 0x00016c4c - remove a car from the recently-rode list. */
#include "gtgarage.h"

void car_collection_clear_recent(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                                 u32 colour)
{
    (void)unused;
    car_collection_list_remove(c, c->recent, code_low, code_high, (u8)colour);
}
