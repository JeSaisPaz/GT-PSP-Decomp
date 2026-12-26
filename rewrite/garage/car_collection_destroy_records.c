/* GT PSP EBOOT 0x00016774 - free the owned-car record array of a collection. */
#include "gtgarage.h"

void car_collection_destroy_records(GtCarCollectionData *c)
{
    if (GT_LOAD_P(CarCollectionRecord, c->records) != 0) {
        gt_mem_free(GT_LOAD_P(CarCollectionRecord, c->records));
        GT_STORE_P(c->records , 0);
    }
}
