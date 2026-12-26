/* GT PSP EBOOT 0x0028e2dc - try_cast template for the global class meta type. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 gt_value_convert_class(GT_PTR32(GtAdhocObject) *out_slot, GT_PTR32(GtAdhocObject) *src_slot)
{
    GtAdhocObject *object;
    void *cls;

    object = GT_LOAD_P(GtAdhocObject, *src_slot);
    if (object != 0) {
        cls = gt_class_meta_getter_0028e1a8();
        if (gt_object_matches_group_272f20(object, cls) != 0) {
            gt_holder_assign(out_slot, GT_LOAD_P(GtAdhocObject, *src_slot));
            return 1;
        }
    }
    return 0;
}
