/* GT PSP EBOOT 0x00275980 - Object.defined native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_object_defined(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                          u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *object;
    u32 is_defined;

    if (argc != 1u)
        return;
    object = GT_LOAD_P(GtAdhocObject, *self);
    if (object == 0)
        gt_assert_fail(s_HObject_004ace38);
    is_defined = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_defined, GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl)->defined)(object, argv);
    gt_ad_hoc_return_bool(result, is_defined);
}
