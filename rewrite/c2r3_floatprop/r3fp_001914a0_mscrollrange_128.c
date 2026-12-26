/* GT PSP EBOOT 0x001914a0 - mscrollrange float property at +0x128. */
#include "c2r3_floatprop.h"

u32 r3fp_001914a0_mscrollrange_128(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder)
{
    R3FPFace *face = 0;
    if (mode == 0) {
        R3FPSlot temp;
        float value;
        r3fp_fill_scrollrange_00191460((GT_PTR32(R3FPFace) *) &face, owner);
        if (face == 0) {
            r3fp_assert_00257b7c(r3fp_msg_mscrollrange_004a0294);
            value = r3fp_float_bits(0xafb10004u);
        } else {
            value = face->f_128;
        }
        r3fp_make_float_00283eec(&temp, value);
        if (result != &temp)
            r3fp_assign_smart_00257ad8(result, GT_LOAD_P(R3FPScriptObject, temp.value_00));
        (void)r3fp_release_002579ec(&temp);
        return r3fp_release_002579ec(&face);
    }
    if (mode != 1)
        return 1;
    {
        R3FPScriptObject *member;
        float value;
        r3fp_fill_scrollrange_00191460((GT_PTR32(R3FPFace) *) &face, owner);
        if (face == 0)
            r3fp_assert_00257b7c(r3fp_msg_mscrollrange_004a0294);
        member = GT_LOAD_P(R3FPScriptObject, holder->value_00);
        if (member == 0)
            r3fp_assert_00257b7c(r3fp_msg_hobject_scrollrange_004a0208);
        value = GT_LOAD_FN(GtFn_R3FPScriptVtable_float_value, GT_LOAD_P(const R3FPScriptVtable, member->vtable_000)->float_value)(member);
        face->f_128 = value;
        return r3fp_release_002579ec(&face);
    }
}
