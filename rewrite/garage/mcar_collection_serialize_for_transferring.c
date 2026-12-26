/* GT PSP EBOOT 0x0001af0c - MCarCollection.serializeForTransferring. */
#include "gtgarage.h"

u32 mcar_collection_serialize_for_transferring(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                                GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHValue record;
    s32 size;
    void *inner;

    (void)argc;
    (void)argv;
    GT_CAR_COLLECTION_CORE(c, ctx);
    size = car_collection_record_offset(c);
    FUN_002910d0(&record, 0, (u32)size, 16);
    inner = GT_LOAD_P(void, ((GtHValueBinary *)GT_LOAD_P(GtHObject, record.object))->data);
    (void)car_collection_serialize(c, inner);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, record.object));
    return gt_hvalue_release(&record);
}
