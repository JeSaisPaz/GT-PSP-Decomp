/* GT PSP EBOOT 0x00225fd8 - MSystemConfiguration.GetEnterButtonAssign native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_msystem_configuration_get_enter_button_assign(GT_PTR32(GtAdhocObject) *result)
{
    GtAdhocString *chars GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;
    u8 tmp[16];

    chars = 0;
    value = 0;
    if (gt_enter_button_query_00415bec(gt_enter_button_parameter_004f2540) == 0)
        gt_string_from_cstr(&chars, s_cross_004a7b64, tmp);
    else
        gt_string_from_cstr(&chars, s_circle_004a7b5c, tmp);
    gt_new_string_object_002692d4((GT_PTR32(GtAdhocObject) *) &value, (GT_PTR32(GtAdhocString) *) &chars);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    gt_holder_release(&value);
    gt_string_drop_cow(chars, tmp);
}
