/* GT PSP EBOOT 0x00017950 - count cars owned by only one of two collections. */
#include "gtgarage.h"

void car_collection_diff(GtCarCollectionData *a, GtCarCollectionData *b, u32 *a_only, u32 *b_only)
{
    *a_only = car_collection_copy_disable(a, b, 1);
    *b_only = car_collection_copy_disable(b, a, 1);
}
