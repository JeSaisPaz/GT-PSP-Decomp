/* GT PSP EBOOT 0x0027828c - try_cast template for the calling module's class. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 gt_holder_check_assign(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocObject) *src_slot)
{
    GtAdhocObject *object;
    void *cls;

    object = GT_LOAD_P(GtAdhocObject, *src_slot);
    if (object != 0) {
        cls = gt_module_class_getter_00277c88();
        if (gt_object_matches_group_272f20(object, cls) != 0) {
            gt_holder_assign(out_slot, GT_LOAD_P(GtAdhocObject, *src_slot));
            return 1;
        }
    }
    return 0;
}
