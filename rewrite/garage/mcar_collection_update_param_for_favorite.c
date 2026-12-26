/* GT PSP EBOOT 0x0001ae14 - MCarCollection.updateParamForFavorite. */
#include "gtgarage.h"

void mcar_collection_update_param_for_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                              GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHValue holder;
    GtCarParameterHandle *entry;
    u32 updated;

    if (argc <= 0)
        return;
    GT_CAR_COLLECTION_CORE(c, ctx);
    mcar_parameter_self_from(&holder, argv);
    if (GT_LOAD_P(GtHObject, holder.object) == 0)
        gt_hvalue_throw(s_MCarParameter_0049a188);
    entry = mcar_parameter_engine_of(GT_LOAD_P(GtHObject, holder.object));
    gt_hvalue_release(&holder);
    updated = car_collection_update_favorite(c, entry);
    /* Engine function returns the update status; the wrapper publishes it as an int. */
    GT_RETURN_BOOL(out, updated);
}
