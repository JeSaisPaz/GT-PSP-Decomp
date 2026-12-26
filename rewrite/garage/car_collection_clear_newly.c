/* GT PSP EBOOT 0x00016c30 - remove a car from the newly-gained list. */
#include "gtgarage.h"

void car_collection_clear_newly(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                                u32 colour)
{
    (void)unused;
    car_collection_list_remove(c, c->newly_gained, code_low, code_high, (u8)colour);
}
