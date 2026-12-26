/* GT PSP EBOOT 0x00016968 - record the car currently being ridden when it is owned. */
#include "gtgarage.h"

s32 car_collection_ride_record(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                               u32 colour)
{
    s32 count;

    count = (s32)car_collection_record_count_at(c, unused, code_low, code_high, colour);
    if (count <= 0)
        return 0;
    c->riding_colour = colour;
    c->riding_code_low = code_low;
    c->riding_code_high = code_high;
    return 1;
}
