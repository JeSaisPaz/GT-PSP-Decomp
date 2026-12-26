/* GT PSP EBOOT 0x000167ac - initialise collection state for a number of car records. */
#include "gtgarage.h"

void *car_collection_init(GtCarCollectionData *c, s32 record_count)
{
    u32 size = (u32)record_count * 0x22u;
    c->riding_code_low = 0xFFFFFFFFu;
    c->record_count = record_count;
    c->riding_code_high = 0xFFFFFFFFu;
    c->my_car_type_count = 0;
    c->my_all_car_count = 0;
    c->riding_colour = 0;
    gt_guest_memset(c->recent, 0, 400);
    gt_guest_memset(c->newly_gained, 0, 400);
    GT_STORE_P(c->records , (GtCarCollectionRecord *)gt_mem_alloc(0x10u, size));
    return gt_guest_memset(GT_LOAD_P(CarCollectionRecord, c->records), 0, size);
}
