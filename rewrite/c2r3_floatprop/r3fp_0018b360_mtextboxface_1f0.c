/* GT PSP EBOOT 0x0018b360 - mtextboxface float property at +0x1f0. */
#include "c2r3_floatprop.h"

u32 r3fp_0018b360_mtextboxface_1f0(R3FPSlot *result, R3FPOwner *owner, s32 mode, R3FPSlot *holder)
{
    R3FPFace *face = 0;
    if (mode == 0) {
        R3FPSlot temp;
        float value;
        r3fp_fill_textboxface_0018a170((GT_PTR32(R3FPFace) *) &face, owner);
        if (face == 0) {
            r3fp_assert_00257b7c(r3fp_msg_mtextboxface_0049fcb8);
            value = r3fp_float_bits(0x02403021u);
        } else {
            value = face->f_1f0;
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
        r3fp_fill_textboxface_0018a170((GT_PTR32(R3FPFace) *) &face, owner);
        if (face == 0)
            r3fp_assert_00257b7c(r3fp_msg_mtextboxface_0049fcb8);
        member = GT_LOAD_P(R3FPScriptObject, holder->value_00);
        if (member == 0)
            r3fp_assert_00257b7c(r3fp_msg_hobject_textboxface_0049fc7c);
        value = GT_LOAD_FN(GtFn_R3FPScriptVtable_float_value, GT_LOAD_P(const R3FPScriptVtable, member->vtable_000)->float_value)(member);
        face->f_1f0 = value;
        return r3fp_release_002579ec(&face);
    }
}
