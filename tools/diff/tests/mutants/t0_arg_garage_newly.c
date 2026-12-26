/* GT PSP EBOOT 0x00016c84 - add a car to the newly-gained list. */
#include "../../../../rewrite/garage/gtgarage.h"

void car_collection_add_newly(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                              u32 colour)
{
    (void)unused;
    volatile u32 r = car_collection_list_add(c, c->newly_gained, code_low, code_high, (u8)(colour + 1u));
    (void)r;
}
